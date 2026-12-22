; GrassLOD vertex shader (vs_2_0). One camera-facing card = 4 vertices.
;
; Inputs (see GrassVertex in glod_grass.h):
;   v0  TEXCOORD0  centre x, centre y, ground z, card height
;   v1  NORMAL     terrain normal * 0.5 + 0.5 (xyz), fade key (w)
;   v2  COLOR0     grass colour (rgb)
;   v3  TEXCOORD1  side (-1/+1), up (0/1), half width, texture column (0/1)
; Constants:
;   c0-c3  view-projection matrix (transposed)
;   c4     camera x, y, z, time (s)
;   c5     near fade start, 1/near fade length, far fade end, 1/far fade length
;   c6     direction towards the sun (xyz), how upright the lighting normal is (w)
;   c7     sunlight colour (rgb), brightness at the card bottom (w)
;   c8     ambient colour (rgb), brightness at the card top (w)
;   c9     wind sway x, y (world units at the top), sways per second, sink into ground
;   c10    0, 1, 2, 3
;   c11    fog start, 1/fog length, fog on (0/1), 0
;   c12    wind phase per unit x, per unit y, 0.25, 0.5
;   c13    -translucency (x): sunlight through the blades when looking towards the sun
vs_2_0
dcl_texcoord0 v0
dcl_normal v1
dcl_color v2
dcl_texcoord1 v3

; Horizontal direction to the camera and distance.
add r0.xy, c4.xy, -v0.xy
mul r1.xy, r0.xy, r0.xy
add r1.x, r1.x, r1.y
rsq r1.y, r1.x
rcp r1.z, r1.y                  ; r1.z = distance
mul r0.xy, r0.xy, r1.y          ; unit vector to the camera
mov r2.x, -r0.y                 ; card's sideways direction
mov r2.y, r0.x

; Fade in near the game's own grass, fade out at the far edge. Each card
; has a random key; it is drawn while the fade value is at least its key.
add r3.x, r1.z, -c5.x
mul r3.x, r3.x, c5.y
add r3.y, c5.z, -r1.z
mul r3.y, r3.y, c5.w
min r3.x, r3.x, r3.y
max r3.x, r3.x, c10.x
min r3.x, r3.x, c10.y
mad r3.y, r3.x, -c10.z, c10.w   ; smoothstep: f*f*(3-2f)
mul r3.z, r3.x, r3.x
mul r3.x, r3.z, r3.y
sge r3.w, r3.x, v1.w            ; 1 = visible, 0 = hidden

; Terrain normal and slope (dz/dx, dz/dy = -n.xy / n.z).
mad r4.xyz, v1, c10.z, -c10.y
rcp r4.w, r4.z
mul r7.xy, r4.xy, -r4.w

; Corner position: sideways by +-half width, bottom follows the slope.
mul r5.x, v3.x, v3.z
mul r6.xy, r2.xy, r5.x
mul r7.z, r6.x, r7.x
mad r7.z, r6.y, r7.y, r7.z
add r7.z, r7.z, v0.z
add r7.z, r7.z, -c9.w
add r8.xy, v0.xy, r6.xy
mad r8.z, v3.y, v0.w, r7.z
mov r8.w, c10.y

; Wind: smooth back-and-forth sway of the card top.
mul r9.x, c4.w, c9.z
mad r9.x, v0.x, c12.x, r9.x
mad r9.x, v0.y, c12.y, r9.x
frc r9.x, r9.x
mad r9.x, r9.x, c10.z, -c10.y
abs r9.x, r9.x
mad r9.y, r9.x, -c10.z, c10.w
mul r9.z, r9.x, r9.x
mul r9.x, r9.z, r9.y
mad r9.x, r9.x, c10.z, -c10.y
mul r9.x, r9.x, v3.y
mad r8.xy, c9.xy, r9.x, r8.xy

; Project. Hidden cards collapse to a point and draw nothing.
dp4 r10.x, r8, c0
dp4 r10.y, r8, c1
dp4 r10.z, r8, c2
dp4 r10.w, r8, c3
mul oPos, r10, r3.w

; Light like the terrain: ambient + sun * max(0, N.L), with the normal
; tilted towards straight up because grass stands upright.
add r5.x, c10.y, -c6.w
mul r5.xyz, r4, r5.x
add r5.z, r5.z, c6.w
dp3 r5.w, r5, r5
rsq r5.w, r5.w
mul r5.xyz, r5, r5.w
dp3 r6.x, r5, c6
max r6.x, r6.x, c10.x
mad r6.xyz, c7, r6.x, c8

; Backlit grass glows: sunlight comes through the blades when the camera
; looks towards the sun (the sun's horizontal direction against the card's).
mul r11.xy, r0.xy, c6.xy
add r11.x, r11.x, r11.y
mul r11.x, r11.x, c13.x
max r11.x, r11.x, c10.x
mad r6.xyz, c7, r11.x, r6
mul r6.xyz, r6, v2
add r7.x, c8.w, -c7.w
mad r7.x, r7.x, v3.y, c7.w      ; darker at the bottom, brighter at the top
mul oD0.xyz, r6, r7.x
mov oD0.w, c10.y

; Texture coordinates: left or right half of the blade texture.
add r7.y, v3.x, c10.y
mul r7.y, r7.y, c12.z
mad r7.x, v3.w, c12.w, r7.y
add r7.y, c10.y, -v3.y
mov oT0.xy, r7.xy

; Fog amount by view depth, like the game's terrain.
add r9.x, r10.w, -c11.x
mul r9.x, r9.x, c11.y
max r9.x, r9.x, c10.x
min r9.x, r9.x, c10.y
mul r9.x, r9.x, c11.z
mov oT1, r9.x
