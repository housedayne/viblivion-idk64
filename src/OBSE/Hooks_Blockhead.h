// Calls the game makes into the built-in Blockhead (Blockhead.cpp): other files for a character's head, body, clothes and
// animations. Types.h only.
#pragma once
#ifdef VIBLIVION_OBSE

#include "Types.h"

class Animation;
class BipedAnim;
class TESForm;
class TESModel;
class TESNPC;
struct FaceGenNpcData;
template <class T> class BSStringT;

namespace OBSEHooks
{
    // TESRace::GetFaceGenData, at the end, and where the same is gathered by hand: swaps the files of the head.
    void HeadFiles(TESNPC* apNPC, FaceGenNpcData& arData);
    // BSFaceGenManager::PrepareHeadForShaders: the wrinkles for an age. As GetAsNearestDetailDDSFile.
    const char* AgeTexture(BSStringT<char>& arFile, const FaceGenNpcData& arData, SInt32 aiAge);
    // The model of a bare body part; apOwn (may be 0) is the race's.
    TESModel* BodyModel(TESNPC* apNPC, SInt32 aiPart, TESModel* apOwn);
    // The texture of a bare body part, in Textures; apOwn is the race's. False if there is none.
    bool BodyTexture(TESNPC* apNPC, SInt32 aiPart, const char* apOwn, BSStringT<char>& arFile);
    // The file that tints a bare body part; apOwn if it isn't replaced.
    TESModel* BodyTint(TESNPC* apNPC, SInt32 aiPart, TESModel* apOwn);
    // TESBipedModelForm::AddToBiped, once an item is on: asks the scripts for another look.
    void WornModel(BipedAnim* apBiped, TESForm* apItem, SInt32 aiSlot);
    // TESObjectREFR::InitAnimation, for a living NPC; apPath is the folder of its skeleton.
    void AddAnimations(TESNPC* apNPC, Animation* apAnimation, const char* apPath);
    // BSShaderManager::GetModifiedTextureFilename cuts "_n" and the like off a name before it adds its own. True if what
    // follows the underscore is the name of a body part instead.
    bool IsPartName(const char* apPath, const char* apUnderscore);
    // The inventory's idle animations: the file to play for this one, or 0.
    const char* InventoryIdle(const char* apFolder, const char* apName);
}

#endif
