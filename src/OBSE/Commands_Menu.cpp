#include "OBSE/obse_prefix.h"
#include "OBSE/Commands_Menu.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Script.h"
#include "OBSE/ScriptUtils.h"

#if OBLIVION

#include "OBSE/GameObjects.h"
#include "OBSE/GameTiles.h"
#include "OBSE/GameMenus.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameForms.h"
#include "OBSE/StringVar.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/ExpressionEvaluator.h"
#include "OBSE/Hooks_Gameplay.h"
#include "OBSE/Hooks_MenuQue.h"
#include "OBSE/GameData.h"
#include "OBSE/Utilities.h"
#include "Oblivion/Interface/QuantityMenu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/ClassMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Interface/Menus/EnchantmentMenu.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/LoadMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/Menus/MessageMenu.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/SaveMenu.h"
#include "Oblivion/Interface/Menus/SpellPurchaseMenu.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/MapMarkerData.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESScript.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/Settings/Setting.h"
#include <mbstring.h>

// the game's message box callbacks GetMessageBoxType recognises
static const MessageMenuCallback ContainerMenuCallback =		&ContainerMenu::SetAgreedTo;
static const MessageMenuCallback SpellPurchaseCallback =		&SpellPurchaseMenu::DoAction;
static const MessageMenuCallback PoisonConfirmCallback =		&PlayerCharacter::PoisonWeapon;
static const MessageMenuCallback OverwriteSaveGameCallback =	&SaveMenu::ConfirmSaveOver;
static const MessageMenuCallback LoadGameCallback =			&LoadgameMenu::ConfirmLoadGame;
static const MessageMenuCallback MissingContentCallback =		&InterfaceManager::LocalMessgeResults;
static const MessageMenuCallback ShowMessageBox_Callback =		&Script::HandleMessageMenu;

extern SettingT<GameSettingCollection> sNoRepairMagic;
extern SettingT<GameSettingCollection> sBuy;
extern SettingT<GameSettingCollection> sSell;
extern SettingT<GameSettingCollection> sGiveAway;
extern SettingT<GameSettingCollection> sConfirmBuySpell;
extern SettingT<GameSettingCollection> sPoisonConfirmMessage;
extern SettingT<GameSettingCollection> sPoisonBowConfirmMessage;
extern SettingT<GameSettingCollection> sSaveOverSaveGame;
extern SettingT<GameSettingCollection> sLoadFromMainMenu;
extern SettingT<GameSettingCollection> sLoadWhilePlaying;
extern SettingT<GameSettingCollection> sSaveGameContentIsMissing;

// OBSE GetGameSetting + find(s) == 0
static bool MessageStartsWith(const std::string& msgText, SettingT<GameSettingCollection>& setting)
{
	const char* s = setting.String();
	return s && msgText.find(s) == 0;
}

static bool Cmd_GetActiveMenuMode_Execute(COMMAND_ARGS)
{
	result = 0;
	InterfaceManager* intfc = InterfaceManager::Instance(false, false);
	if (!intfc) return true;
	if (intfc->pOverTileMenu) {
		result = intfc->pOverTileMenu->iClass;
		return true;
	}
	//Try to use the tile containing menu, as activeMenu is null using keyboard
	Tile* activeTile = GetActiveTile();
	if (activeTile) {
		Menu* menu = Tile_GetContainingMenu(activeTile);
		if (menu)
			result = menu->iClass;
	}

	return true;
}

enum eMenuValue {
	//no params
	kMenu_Soulgem,
	kMenu_EnchantItem,
	kMenu_Barter,
	kMenu_ContainerView,

	//one optional int param
	kMenu_Selection,
	kMenu_Object,
	kMenu_Ref,
	kMenu_Filter,

	//one int param
	kMenu_Ingredient,
	kMenu_IngredientCount,
	kMenu_Apparatus
};

union MenuInfo {
	const TESForm* form = NULL;
	UInt32	 integer;
};

static bool GetActiveMenuElement(COMMAND_ARGS, eMenuValue whichValue, MenuInfo* out, UInt32 whichMenu = 0)
{
	InterfaceManager* intfc = InterfaceManager::Instance(false, false);
	if (!intfc)
		return false;
	//pOverTileTarget is the mouse selection, null when using keyboard; pMouseOverTarget then holds the keyboard selection
	Tile* activeTile = GetActiveTile();
	//pOverTileMenu is null when using keyboard, get the menu from the tile
	Menu* activeMenu = intfc->pOverTileMenu ? intfc->pOverTileMenu : (activeTile ? Tile_GetContainingMenu(activeTile) : NULL);

	bool gotValue = false;
	UInt32 intArg = -1;

	//Extract arguments
	if (whichValue < kMenu_Ingredient && whichValue >= kMenu_Selection)	//optional int param specifies menu type
	{
		ExtractArgs(PASS_EXTRACT_ARGS, &intArg);
		if (intArg != -1)
			activeMenu = GetMenuByType(intArg);
	}
	else if (whichValue >= kMenu_Ingredient)
	{
		ExtractArgs(PASS_EXTRACT_ARGS, &intArg);
		if (intArg == -1)
			return false;
	}

	if (whichMenu)	//specific menu, so look it up directly
		activeMenu = GetMenuByType(whichMenu);

	if (!activeMenu)
		return false;

	//get element based on menu type
	switch (activeMenu->iClass)
	{
	case kMenuType_Message:
		{
			MessageMenu* msgMenu = (MessageMenu*)activeMenu;
			switch (whichValue)
			{
			case kMenu_Object:
				if (MessageMenu_IsScriptMessageBox(msgMenu))
				{
					out->form = LookupFormByID(MessageBox_GetScriptRefID());
					gotValue = true;
				}
				else
					out->form = 0;
			default:
				break;
			}
		}
		break;
	case kMenuType_Alchemy:
		{
			AlchemyMenu* menu = (AlchemyMenu*)activeMenu;
			switch (whichValue)
			{
			case kMenu_Object:
				out->form = AlchemyMenu_GetPotion(menu);
				gotValue = true;
				break;
			case kMenu_Ingredient:
				out->form = AlchemyMenu_GetIngredientItem(menu, intArg);
				gotValue = true;
				break;
			case kMenu_IngredientCount:
				out->integer = AlchemyMenu_GetIngredientCount(menu, intArg);
				gotValue = true;
				break;
			case kMenu_Apparatus:
				out->form = AlchemyMenu_GetApparatus(menu, intArg);
				gotValue = true;
				break;
			default:
				break;
			}
		}
		break;
	case kMenuType_Container:
		{
			ContainerMenu* menu = (ContainerMenu*)activeMenu;
			switch (whichValue)
			{
			case kMenu_ContainerView:
				if (menu->bContainerShown)
					out->integer = 0;
				else
					out->integer = 1;
				gotValue = true;
				break;
			case kMenu_Ref:
				{
					out->form = menu->GetContainer();
					gotValue = true;
					break;
				}
			case kMenu_Filter:
				out->integer = ContainerMenu_GetFilter(menu);
				gotValue = true;
				break;
			case kMenu_Selection:
				{
					if (activeTile)
					{
						float fIndex;
						if (Tile_GetFloatValue(activeTile, kTileValue_user11, &fIndex))
						{
							UInt32 index = fIndex;
							if (menu->bContainerShown)
								out->form = GetInventoryItemByIndex(menu->GetContainer(), index, menu->bIsBarter);
							else
								out->form = GetInventoryItemByIndex(pPlayer, index, 0);
							gotValue = true;
						}
					}
				}
				break;
			case kMenu_Barter:
				out->integer = menu->bIsBarter;
				gotValue = true;
				break;
			default:
				break;
			}
			break;
		}
	case kMenuType_Magic:
		{
			MagicMenu* menu = (MagicMenu*)activeMenu;
			switch (whichValue)
			{
			case kMenu_Selection:
				{
					if (activeTile && MagicMenu_GetFilter(menu) != 8)	// not the active effects page
					{
						float fIndex;
						if (Tile_GetFloatValue(activeTile, kTileValue_user13, &fIndex)) {
							DEBUG_PRINT("Index of active magic item: %.0f", fIndex);
							UInt32 index = fIndex;
							float fObjType;
							if (Tile_GetFloatValue(activeTile, kTileValue_user7, &fObjType)) {
								if (fObjType == 8)	{	// a scroll
									TESForm* form = MagicMenu_GetMagicItemForIndex(index);
									if (form) {
										out->form = form;
										gotValue = true;
									}
								}
								else {	// a spell
									out->form = MagicMenu_GetNthSpell(menu, index-1);
									gotValue = true;
								}
							}
						}
					}
				}
				break;
			case kMenu_Filter:
				out->integer = MagicMenu_GetFilter(menu);
				gotValue = true;
				break;
			default:
				break;
			}
			break;
		}
	case kMenuType_SpellPurchase:
		{
			SpellPurchaseMenu* menu = (SpellPurchaseMenu*)activeMenu;
			switch (whichValue)
			{
			case kMenu_Selection:
				{
					if (activeTile)
					{
						float fIndex;
						if (Tile_GetFloatValue(activeTile, kTileValue_user0, &fIndex))
						{
							UInt32 index = fIndex;
							out->form = SpellPurchaseMenu_GetNthSpell(menu, index);
							gotValue = true;
						}
					}
					break;
				}
			case kMenu_Ref:
				{
					out->form = SpellPurchaseMenu_GetMerchant(menu);
					gotValue = true;
					break;
				}
			default:
				break;
			}
		}
		break;
	case kMenuType_Enchantment:
		{
			EnchantmentMenu* menu = (EnchantmentMenu*)activeMenu;
			switch (whichValue)
			{
			case kMenu_Soulgem:
				if (menu->pSoulGem)
				{
					out->form = menu->pSoulGem->GetContainerObject();
					gotValue = true;
				}
				break;
			case kMenu_EnchantItem:
				out->form = menu->pEnchantment;
				gotValue = true;
				break;
			default:
				break;
			}
		}
		break;
	case kMenuType_Book:
		{
			BookMenu* menu = (BookMenu*)activeMenu;
			switch (whichValue)
			{
			case kMenu_Ref:
				out->form = menu->GetBook();
				gotValue = true;
				break;
			case kMenu_Object:
				out->form = BookMenu_GetBook(menu);
				gotValue = true;
				break;
			default:
				break;
			}
		}
		break;
	case kMenuType_Inventory:
		{
			InventoryMenu* menu = (InventoryMenu*)activeMenu;
			switch (whichValue)
			{
			case kMenu_Selection:
				{
					if (activeTile)
					{
						float fIndex;
						if (Tile_GetFloatValue(activeTile, kTileValue_user11, &fIndex))
						{
							UInt32 index = fIndex;
							out->form = GetInventoryItemByIndex(pPlayer, index, 0);
							gotValue = true;
						}
					}
				}
				break;
			case kMenu_Filter:
				out->integer = InventoryMenu_GetFilter(menu);
				gotValue = true;
				break;
			default:
				break;
			}
		}
		break;
	case kMenuType_Dialog:
		{
			DialogMenu* menu = (DialogMenu*)activeMenu;
			switch (whichValue)
			{
			case kMenu_Ref:
				out->form = menu->GetSpeaker();
				gotValue = true;
				break;
			default:
				break;
			}
		}
		break;
	case kMenuType_Recharge:
		{
			RechargeMenu* menu = (RechargeMenu*)activeMenu;
			switch (whichValue)
			{
			case kMenu_Ref:
				out->form = menu->pActor;
				gotValue = true;
				break;
			default:
				break;
			}
		}
		break;
	default:
		break;
	}

	return gotValue;
}

static bool Cmd_GetEnchMenuEnchItem_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	MenuInfo info;
	if (GetActiveMenuElement(PASS_COMMAND_ARGS, kMenu_EnchantItem, &info, kMenuType_Enchantment) && info.form)
		*refResult = info.form->GetFormID();

	return true;
}

static bool Cmd_GetEnchMenuSoulgem_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	MenuInfo info;
	if (GetActiveMenuElement(PASS_COMMAND_ARGS, kMenu_Soulgem, &info, kMenuType_Enchantment) && info.form)
		*refResult = info.form->GetFormID();

	return true;
}

static bool Cmd_GetActiveMenuSelection_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	MenuInfo info;
	if (GetActiveMenuElement(PASS_COMMAND_ARGS, kMenu_Selection, &info) && info.form)
	{
		*refResult = info.form->GetFormID();
		if (IsConsoleMode())
			Console_Print("GetActiveMenuSelection >> %s (%08x)", GetFullName(const_cast<TESForm*>(info.form)), info.form->GetFormID());
	}

	return true;
}

static bool Cmd_GetActiveMenuObject_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	MenuInfo info;
	if (GetActiveMenuElement(PASS_COMMAND_ARGS, kMenu_Object, &info) && info.form)
		*refResult = info.form->GetFormID();

	return true;
}

static bool Cmd_GetActiveMenuRef_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	MenuInfo info;
	if (GetActiveMenuElement(PASS_COMMAND_ARGS, kMenu_Ref, &info) && info.form)
		*refResult = info.form->GetFormID();

	return true;
}

static bool Cmd_GetActiveMenuFilter_Execute(COMMAND_ARGS)
{
	result = 0;

	MenuInfo info;
	if (GetActiveMenuElement(PASS_COMMAND_ARGS, kMenu_Filter, &info))
		result = info.integer;

	return true;
}

static bool Cmd_IsBarterMenuActive_Execute(COMMAND_ARGS)
{
	result = 0;

	MenuInfo info;
	if (GetActiveMenuElement(PASS_COMMAND_ARGS, kMenu_Barter, &info))
		result = (info.integer) ? 1 : 0;

	return true;
}

static bool Cmd_GetAlchMenuIngredient_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	MenuInfo info;
	if (GetActiveMenuElement(PASS_COMMAND_ARGS, kMenu_Ingredient, &info, kMenuType_Alchemy) && info.form)
		*refResult = info.form->GetFormID();

	return true;
}

static bool Cmd_GetAlchMenuIngredientCount_Execute(COMMAND_ARGS)
{
	result = -1;

	MenuInfo info;
	if (GetActiveMenuElement(PASS_COMMAND_ARGS, kMenu_IngredientCount, &info, kMenuType_Alchemy))
		result = info.integer;

	return true;
}

static bool Cmd_GetAlchMenuApparatus_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	MenuInfo info;
	if (GetActiveMenuElement(PASS_COMMAND_ARGS, kMenu_Apparatus, &info, kMenuType_Alchemy) && info.form)
		*refResult = info.form->GetFormID();

	return true;
}

static bool Cmd_CloseAllMenus_Execute(COMMAND_ARGS)
{
	Interface::EmergencyCloseAllMenusAndBreakStuff();
	return true;
}

static bool Cmd_GetContainerMenuView_Execute(COMMAND_ARGS)
{
	result = -1;

	MenuInfo info;
	if (GetActiveMenuElement(PASS_COMMAND_ARGS, kMenu_ContainerView, &info, kMenuType_Container))
		result = info.integer;

	return true;
}

enum MenuValueType{
	kGetFloat,
	kSetFloat,
	kGetString,
	kSetString,
	kExists
};

static bool GetSetMenuValue_Execute(COMMAND_ARGS, UInt32 mode)
{
	const char* separatorChar = GetSeparatorChars(scriptObj);
	char stringArg[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	float newFloatVal = 0;
	char* newStringVal = NULL;

	char* componentPath = stringArg;

	bool bExtracted = false;
	switch (mode)
	{
	case kGetFloat:
	case kGetString:
	case kExists:
		bExtracted = ExtractFormatStringArgs(0, stringArg, paramInfo, arg1, opcodeOffset, scriptObj, eventList, kCommandInfo_GetMenuFloatValue.numParams, &menuType);
		break;
	case kSetFloat:
		bExtracted = ExtractFormatStringArgs(0, stringArg, paramInfo, arg1, opcodeOffset, scriptObj, eventList, kCommandInfo_SetMenuFloatValue.numParams, &menuType, &newFloatVal);
		break;
	case kSetString:
		{
			bExtracted = ExtractFormatStringArgs(0, stringArg, paramInfo, arg1, opcodeOffset, scriptObj, eventList, kCommandInfo_GetMenuFloatValue.numParams, &menuType);
			// extract new value from format string
			char* context = NULL;
			componentPath = (char*)(_mbstok_s((unsigned char*)stringArg, (const unsigned char*)separatorChar, (unsigned char**)&context));
			newStringVal = (char*)(_mbstok_s(NULL, (const unsigned char*)separatorChar, (unsigned char**)&context));

			bExtracted = (bExtracted && componentPath && newStringVal);
		}
		break;
	}

	const char* strToAssign = "";

	if (bExtracted)
	{
		Menu* menu = GetMenuByType(menuType);
		if (menu && menu->GetMenuTile())
		{
			Tile::Value* val = Tile_GetValueByName(menu->GetMenuTile(), componentPath);
			if (val)
			{
				switch (mode)
				{
				case kExists:
					result = 1;
					break;
				case kGetFloat:
					if (TileValue_IsNum(val))
						result = val->fValue;
					break;
				case kSetFloat:
					TileValue_SetIsNum(val, true);
					Tile_UpdateFloat(val->pParent, val->GetIndex(), newFloatVal);
					break;
				case kGetString:
					if (TileValue_IsString(val))
						strToAssign = val->xString.m_data;
					break;
				case kSetString:
					{
						Tile* parentTile = val->pParent;
						UInt32 id = val->GetIndex();
						TileValue_SetIsNum(val, false);
						Tile_UpdateString(parentTile, id, newStringVal);
						Tile_SetStringValue(parentTile, id, newStringVal);
						parentTile->PostParse(id, 0, newStringVal);
					}
					break;
				}
			}
		}
	}

	if (mode == kGetString)		// need to assign even if errors occur during arg extraction/value retrieval
		AssignToStringVar(PASS_COMMAND_ARGS, strToAssign ? strToAssign : "");

	return true;
}

static bool Cmd_GetMenuFloatValue_Execute(COMMAND_ARGS)
{
	return GetSetMenuValue_Execute(PASS_COMMAND_ARGS, kGetFloat);
}

static bool Cmd_GetMenuStringValue_Execute(COMMAND_ARGS)
{
	return GetSetMenuValue_Execute(PASS_COMMAND_ARGS, kGetString);
}

static bool Cmd_SetMenuFloatValue_Execute(COMMAND_ARGS)
{
	return GetSetMenuValue_Execute(PASS_COMMAND_ARGS, kSetFloat);
}

static bool Cmd_SetMenuStringValue_Execute(COMMAND_ARGS)
{
	return GetSetMenuValue_Execute(PASS_COMMAND_ARGS, kSetString);
}

static bool Cmd_GetMenuHasTrait_Execute(COMMAND_ARGS)
{
	result = 0;
	return GetSetMenuValue_Execute(PASS_COMMAND_ARGS, kExists);
}

static bool Cmd_SetButtonPressed_Execute(COMMAND_ARGS)
{
	UInt32 button = 0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &button))
	{
		MessageMenu* menu = (MessageMenu*)GetMenuByType(kMenuType_Message);
		if (menu)
			menu->DoClick(MessageMenu::eButton1 + button, 0);
	}

	return true;
}

static bool Cmd_GetActiveUIComponentName_Execute(COMMAND_ARGS)
{
	const char* name = "";

	Tile* actTile = GetActiveTile();
	if (actTile && actTile->GetName()) {
		name = actTile->GetName();
	}
	AssignToStringVar(PASS_COMMAND_ARGS, name);
	return true;
}

static bool Cmd_GetActiveUIComponentFullName_Execute(COMMAND_ARGS)
{
	const char* name = "";
	std::string nameStr;

	Tile* actTile = GetActiveTile();
	if (actTile) {
		nameStr = Tile_GetQualifiedName(actTile);
		name = nameStr.c_str();
	}

	AssignToStringVar(PASS_COMMAND_ARGS, name);
	return true;
}

static bool Cmd_GetActiveUIComponentID_Execute(COMMAND_ARGS)
{
	result = -1;

	Tile* actTile = GetActiveTile();

	if (actTile)
	{
		float id;
		if (Tile_GetFloatValue(actTile, kTileValue_id, &id))
			result = id;
	}

	return true;
}

static bool Cmd_ClickMenuButton_Execute(COMMAND_ARGS)
{
	UInt32 menuType;
	char name[kMaxMessageLength] = { 0 };

	if (ExtractFormatStringArgs(0, name, paramInfo, arg1, opcodeOffset, scriptObj, eventList, kCommandInfo_GetMenuFloatValue.numParams, &menuType))
	{
		Menu* menu = GetMenuByType(menuType);
		if (menu && menu->GetMenuTile())
		{
			UInt32 buttonID = 0;
			Tile* parentTile = NULL;

			if (name[0] == '#')		// component specified by ID rather than name
			{
				buttonID = atoi(name + 1);
				parentTile = Tile_GetChildByIDTrait(menu->GetMenuTile(), buttonID);
			}
			else		// roundabout way of getting a button tile - look up the <id> trait then take the parent tile
			{
				UInt32 nameLen = strlen(name);
				if (nameLen + 4 <= sizeof(name))
				{
					name[nameLen] = '\\';
					name[nameLen+1] = 'i';
					name[nameLen+2] = 'd';
					name[nameLen+3] = '\0';

					Tile::Value* val = Tile_GetValueByName(menu->GetMenuTile(), name);
					if (val)
					{
						buttonID = val->fValue;
						parentTile = val->pParent;
					}
				}
			}

			if (parentTile)
				if (OBSEHooks::MenuClicked(menu, buttonID, parentTile))
					menu->DoClick(buttonID, parentTile);
		}
	}

	return true;
}

static bool Cmd_IsGameMessageBox_Execute(COMMAND_ARGS)
{
	result = 0;
	MessageMenu* menu = (MessageMenu*)GetMenuByType(kMenuType_Message);
	if (menu)	// if not game generated, expression is true
		result = (MessageMenu_GetCallback(menu) == ShowMessageBox_Callback) ? 0 : 1;

	return true;
}

enum MsgBoxType{
	kMsgBox_Unknown,
	kMsgBox_Script,
	kMsgBox_BuyItem,
	kMsgBox_SellItem,
	kMsgBox_GiveItem,
	kMsgBox_BuySpell,
	kMsgBox_PoisonWeapon,
	kMsgBox_OverwriteGame,
	kMsgBox_LoadGame,
	kMsgBox_MissingContent,
	kMsgBox_NoRepairMagic,

	kMsgBox_Max
};

static bool Cmd_GetMessageBoxType_Execute(COMMAND_ARGS)
{
	result = kMsgBox_Unknown;

	MessageMenu* menu = (MessageMenu*)GetMenuByType(kMenuType_Message);
	MessageMenuCallback buttonCallback = menu ? MessageMenu_GetCallback(menu) : NULL;
	Tile* messageText = menu ? MessageMenu_GetText(menu) : NULL;
	if (!menu || !buttonCallback || !messageText)
		return true;

	const char* msg = NULL;
	if (!Tile_GetStringValue(messageText, kTileValue_string, &msg) || !msg)
		return true;

	std::string msgText(msg);

	if (buttonCallback == NULL)
	{
		if (MessageStartsWith(msgText, sNoRepairMagic))
			result = kMsgBox_NoRepairMagic;
	}
	else if (buttonCallback == ShowMessageBox_Callback)
	{
		result = kMsgBox_Script;
	}
	else if (buttonCallback == ContainerMenuCallback)
	{
		if (MessageStartsWith(msgText, sBuy))
			result = kMsgBox_BuyItem;
		else if (MessageStartsWith(msgText, sSell))
			result = kMsgBox_SellItem;
		else if (MessageStartsWith(msgText, sGiveAway))
			result = kMsgBox_GiveItem;
	}
	else if (buttonCallback == SpellPurchaseCallback)
	{
		if (MessageStartsWith(msgText, sConfirmBuySpell))
			result = kMsgBox_BuySpell;
	}
	else if (buttonCallback == PoisonConfirmCallback)
	{
		if (MessageStartsWith(msgText, sPoisonConfirmMessage))
			result = kMsgBox_PoisonWeapon;
		else if (MessageStartsWith(msgText, sPoisonBowConfirmMessage))
			result = kMsgBox_PoisonWeapon;
	}
	else if (buttonCallback == OverwriteSaveGameCallback)
	{
		if (MessageStartsWith(msgText, sSaveOverSaveGame))
			result = kMsgBox_OverwriteGame;
	}
	else if (buttonCallback == LoadGameCallback)
	{
		if (MessageStartsWith(msgText, sLoadFromMainMenu))
			result = kMsgBox_LoadGame;
		else if (MessageStartsWith(msgText, sLoadWhilePlaying))
			result = kMsgBox_LoadGame;
	}
	else if (buttonCallback == MissingContentCallback)
	{
		if (MessageStartsWith(msgText, sSaveGameContentIsMissing))
			result = kMsgBox_MissingContent;
	}

	if (IsConsoleMode())
		Console_Print("GetMessageBoxType >> %.0f", result);

	return true;
}

static Tile* ExtractMenuComponent(COMMAND_ARGS, char* componentNameBuffer)
{
	UInt32 menuType = 0;
	Tile* tile = NULL;

	if (ExtractArgs(PASS_EXTRACT_ARGS, componentNameBuffer, &menuType))
	{
		Menu* menu = GetMenuByType(menuType);
		if (menu)
			tile = Menu_GetComponentByName(menu, componentNameBuffer);
	}

	return tile;
}

static bool Cmd_GetTileTraits_Execute(COMMAND_ARGS)
{
	if (!ExpressionEvaluator::Active())
	{
		ShowRuntimeError(scriptObj, "GetTileTraits must be called within an OBSE expression.");
		return true;
	}

	char buf[kMaxMessageLength] = { 0 };
	UInt32 arrID = g_ArrayMap.Create(kDataType_String, false, scriptObj->GetModIndex());
	result = arrID;

	Tile* tile = ExtractMenuComponent(PASS_COMMAND_ARGS, buf);
	if (tile)
	{
		for (NiTListItem<Tile::Value*>* node = Tile_GetValueList(tile).m_pkHead; node && node->m_element; node = node->m_pkNext)
		{
			Tile::Value* val = node->m_element;
			const char* traitName = Tile_StrIDToStr(val->GetIndex());
			if (TileValue_IsNum(val))
				g_ArrayMap.SetElementNumber(arrID, traitName, val->fValue);
			else
				g_ArrayMap.SetElementString(arrID, traitName, val->xString.m_data ? val->xString.m_data : "");
		}
	}

	return true;
}

static bool Cmd_GetTileChildren_Execute(COMMAND_ARGS)
{
	if (!ExpressionEvaluator::Active())
	{
		ShowRuntimeError(scriptObj, "GetTileChildren must be called within an OBSE expression.");
		return true;
	}

	char buf[kMaxMessageLength] = { 0 };
	UInt32 arrID = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arrID;

	Tile* tile = ExtractMenuComponent(PASS_COMMAND_ARGS, buf);
	if (tile)
	{
		UInt32 idx = 0;
		for (NiTListItem<Tile*>* node = tile->xChildren.m_pkHead; node && node->m_element; node = node->m_pkNext)
		{
			const char* childName = node->m_element->GetName();
			g_ArrayMap.SetElementString(arrID, idx, childName ? childName : "");
			idx++;
		}
	}

	return true;
}

static bool PrintTileInfo(const char* componentPath, Tile* tile)
{
	Console_Print("PrintTileInfo %s", componentPath);
	_MESSAGE("PrintTileInfo %s", componentPath);
	if (!tile)
	{
		Console_Print("   Component not found");
		_MESSAGE("   Component not found");
		return true;
	}

	Console_Print("  Traits:");
	_MESSAGE("  Traits:");
	std::string output;
	for (NiTListItem<Tile::Value*>* node = Tile_GetValueList(tile).m_pkHead; node && node->m_element; node = node->m_pkNext)
	{
		Tile::Value* val = node->m_element;
		output = "   ";
		output += Tile_StrIDToStr(val->GetIndex());
		output += ": ";
		if (TileValue_IsNum(val))
		{
			char num[0x30];
			sprintf_s(num, sizeof(num), "%.4f", val->fValue);
			output += num;
		}
		else if (val->xString.m_data)
			output += val->xString.m_data;

		Console_Print("%s", output.c_str());
		_MESSAGE("%s", output.c_str());
	}

	Console_Print("  Children:");
	_MESSAGE("  Children:");
	for (NiTListItem<Tile*>* node = tile->xChildren.m_pkHead; node && node->m_element; node = node->m_pkNext)
	{
		output = "   ";
		const char* nodeName = node->m_element->GetName();
		output += nodeName ? nodeName : "<UNNAMED NODE>";

		Console_Print("%s", output.c_str());
		_MESSAGE("%s", output.c_str());
	}

	return true;
}

static bool Cmd_PrintTileInfo_Execute(COMMAND_ARGS)
{
	char componentPath[kMaxMessageLength] = { 0 };
	Tile* tile = ExtractMenuComponent(PASS_COMMAND_ARGS, componentPath);
	return PrintTileInfo(componentPath, tile);
}

static bool Cmd_PrintActiveTileInfo_Execute(COMMAND_ARGS)
{
	return PrintTileInfo("< Active Tile >", GetActiveTile());
}

static bool Cmd_GetMapMenuMarkerName_Execute(COMMAND_ARGS)
{
	const char* name = "";

	MapMenu* mapMenu = (MapMenu*)GetMenuByType(kMenuType_Map);
	if (mapMenu)
		name = MapMenu_GetSelectedMarkerName(mapMenu);

	AssignToStringVar(PASS_COMMAND_ARGS, name);
	return true;
}

static bool Cmd_GetMapMenuMarkerRef_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	MapMenu* mapMenu = (MapMenu*)GetMenuByType(kMenuType_Map);
	if (mapMenu)
	{
		TESObjectREFR* markerRef = MapMenu_GetSelectedMarker(mapMenu);
		if (markerRef)
		{
			*refResult = markerRef->GetFormID();
			if (IsConsoleMode())
				Console_Print("GetMapMenuMarkerRef >> %s (%08X)", GetFullName(markerRef), markerRef->GetFormID());
		}
	}

	return true;
}

static bool Cmd_GetBarterItem_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	ContainerMenu* contMenu = (ContainerMenu*)GetMenuByType(kMenuType_Container);
	if (contMenu) {
		TESForm* item = ContainerMenu_GetItem(contMenu);
		if (item) {
			*refResult = item->GetFormID();
		}
	}

	return true;
}

static bool Cmd_GetBarterItemQuantity_Execute(COMMAND_ARGS)
{
	UInt32 quantity = ContainerMenu_GetQuantity();
	result = (quantity == -1) ? -1.0 : quantity;
	DEBUG_PRINT("Quantity: %.2f", result);
	return true;
}

static bool Cmd_GetLastTransactionQuantity_Execute(COMMAND_ARGS)
{
	UInt32 quantity = 0;
	GetLastTransactionInfo(NULL, &quantity);
	result = quantity;
	DEBUG_PRINT("GetLastTransactionQuantity >> %.0f", result);
	return true;
}

static bool Cmd_GetLastTransactionItem_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	GetLastTransactionInfo(&form, NULL);
	UInt32* refResult = (UInt32*)&result;
	*refResult = form ? form->GetFormID() : 0;
	DEBUG_PRINT("GetLastTransactionItem >> %s", GetFullName(form));
	return true;
}

enum {
	kQuantityMenu_Max,
	kQuantityMenu_Cur,
	kQuantityMenu_Item,
};

static bool GetQuantityMenuInfo_Execute(COMMAND_ARGS, UInt32 which)
{
	QuantityMenu* menu = (QuantityMenu*)GetMenuByType(kMenuType_Quantity);
	if (menu) {
		switch (which) {
			case kQuantityMenu_Max:
				result = QuantityMenu_GetMaxQuantity(menu);
				DEBUG_PRINT("GetQMMaximum >> %d", QuantityMenu_GetMaxQuantity(menu));
				return true;
			case kQuantityMenu_Cur:
				{
					Tile* scroll = QuantityMenu_GetScrollBar(menu);
					if (scroll) {
						Tile::Value* val = Tile_GetValueByType(scroll, kTileValue_user7);
						if (val) {
							result = val->fValue;
							DEBUG_PRINT("GetQMCurrent >> %.0f", val->fValue);
						}
					}
				}
				return true;
			case kQuantityMenu_Item:
				{
					TESForm* item = NULL;
					UInt32* refResult = (UInt32*)&result;
					*refResult = 0;

					Tile* itemTile = QuantityMenu_GetItemTile(menu);
					if (itemTile) {
						Tile::Value* val = Tile_GetValueByType(itemTile, kTileValue_user11);
						if (val) {
							UInt32 idx = val->fValue;
							// are we bartering? and what container is open?
							bool bMerchant = false;
							TESObjectREFR* container = pPlayer;
							if (QuantityMenu_GetSourceID(menu) == ContainerMenu::eItem) {
								ContainerMenu* contMenu = (ContainerMenu*)GetMenuByType(kMenuType_Container);
								if (contMenu) {
									container = contMenu->bContainerShown ? contMenu->GetContainer() : container;
									bMerchant = contMenu->bContainerShown && contMenu->bIsBarter;
								}
							}

							item = container ? GetInventoryItemByIndex(container, idx, bMerchant) : NULL;
							*refResult = item ? item->GetFormID() : 0;
							DEBUG_PRINT("GetQMItem >> %s", GetFullName(item));
						}
					}
				}
				return true;
		}
	}
	return true;
}

static bool Cmd_GetQuantityMenuItem_Execute(COMMAND_ARGS)
{
	return GetQuantityMenuInfo_Execute(PASS_COMMAND_ARGS, kQuantityMenu_Item);
}

static bool Cmd_GetQuantityMenuCurrentQuantity_Execute(COMMAND_ARGS)
{
	return GetQuantityMenuInfo_Execute(PASS_COMMAND_ARGS, kQuantityMenu_Cur);
}

static bool Cmd_GetQuantityMenuMaximumQuantity_Execute(COMMAND_ARGS)
{
	return GetQuantityMenuInfo_Execute(PASS_COMMAND_ARGS, kQuantityMenu_Max);
}

enum {
	kSSInfo_Stone	= 0,
	kSSInfo_Old		= 1,
	kSSInfo_New		= 2
};

static bool GetSigilStoneInfo_Execute(COMMAND_ARGS, UInt32 which)
{
	ASSERT(which <= kSSInfo_New);

	TESForm* info[3] = { NULL, NULL, NULL };
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (GetLastSigilStoneInfo(info, &info[1], &info[2]) && info[which]) {
		*refResult = info[which]->GetFormID();
	}

	return true;
}

static bool Cmd_GetLastUsedSigilStone_Execute(COMMAND_ARGS)
{
	return GetSigilStoneInfo_Execute(PASS_COMMAND_ARGS, kSSInfo_Stone);
}

static bool Cmd_GetLastSigilStoneEnchantedItem_Execute(COMMAND_ARGS)
{
	return GetSigilStoneInfo_Execute(PASS_COMMAND_ARGS, kSSInfo_Old);
}

static bool Cmd_GetLastSigilStoneCreatedItem_Execute(COMMAND_ARGS)
{
	return GetSigilStoneInfo_Execute(PASS_COMMAND_ARGS, kSSInfo_New);
}

static bool Cmd_GetClassMenuSelectedClass_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	ClassMenu* theMenu = (ClassMenu*)GetMenuByType(kMenuType_Class);
	if (theMenu){
		TESClass* theClass = ClassMenu_GetSelectedClass(theMenu);
		if (theClass) {
			*refResult = theClass->GetFormID();
		}
	}

	if(IsConsoleMode())
		Console_Print("GetSelectedClass >> (%08X)", *refResult);

	return true;
}

static bool Cmd_GetClassMenuHighlightedClass_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	// make sure the user is actually doing class selection
	ClassMenu* theMenu = (ClassMenu*)GetMenuByType(kMenuType_Class);
	if (!theMenu){
		if(IsConsoleMode())
			Console_Print("GetHighlightedClass >> Class menu not open");
		return true;
	}
	Tile* tile = GetActiveTile();
	if (!tile || !tile->GetParent()){
		if(IsConsoleMode())
			Console_Print("GetHighlightedClass >> Not selecting a class");
		return true;
	}

	if (strcmp(Tile_GetQualifiedName(tile->GetParent()).c_str(), "class_background\\class_list_window\\class_list_pane")){
		if(IsConsoleMode())
			Console_Print("GetHighlightedClass >> Not selecting a class");
		return true;
	}

	// get the name of the highlighted class
	const char* className = "";
	Tile_GetStringValue(tile, kTileValue_user1, &className);
	if (!className)
		className = "";

	// ClassMenu doesn't have a convenient pointer to the highlighted class?
	// So grab the class info from the menu.
	Tile* menuTile = theMenu->GetMenuTile();
	float specialization = 0;
	Tile_GetFloatValue(menuTile, kTileValue_user18, &specialization);

	float attributes[2] = { 0, 0 };
	Tile_GetFloatValue(menuTile, kTileValue_user19, &attributes[0]);
	Tile_GetFloatValue(menuTile, kTileValue_user20, &attributes[1]);

	float skills[7] = { 0 };
	Tile_GetFloatValue(menuTile, kTileValue_user11, &skills[0]);
	Tile_GetFloatValue(menuTile, kTileValue_user12, &skills[1]);
	Tile_GetFloatValue(menuTile, kTileValue_user13, &skills[2]);
	Tile_GetFloatValue(menuTile, kTileValue_user14, &skills[3]);
	Tile_GetFloatValue(menuTile, kTileValue_user15, &skills[4]);
	Tile_GetFloatValue(menuTile, kTileValue_user16, &skills[5]);
	Tile_GetFloatValue(menuTile, kTileValue_user17, &skills[6]);

	// iterate over all classes in the game to find one that matches
	for (BSSimpleList<TESClass*>* node = pDataHandler->GetClassList(); node && node->m_item; node = node->m_pkNext)
	{
		TESClass* theClass = node->m_item;

		if(theClass->IsPlayable())
		{
			if(!strcmp(theClass->GetFullName(), className)){
				if((UInt32)theClass->GetSpecialization() == (UInt32)specialization){
					if((UInt32)theClass->GetPrimaryAttribute() == (UInt32)attributes[0] && (UInt32)theClass->GetSecondaryAttribute() == (UInt32)attributes[1]){
						bool bAttributesMatch = true;
						for (UInt32 i = 0; i < 7; i++) {
							if ((UInt32)theClass->GetMajorSkill(i) != skills[i]) {
								bAttributesMatch = false;
								break;
							}
						}
						if (bAttributesMatch) {
							*refResult = theClass->GetFormID();
							break;
						}
					}
				}
			}
		}
	}

	if(IsConsoleMode())
		Console_Print("GetHighlightedClass >> (%08X)", *refResult);

	return true;
}

static bool Cmd_GetEnchMenuBaseItem_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	EnchantmentMenu* theMenu = (EnchantmentMenu*)GetMenuByType(kMenuType_Enchantment);
	if (theMenu && theMenu->pItemEnchant){
		TESForm* item = theMenu->pItemEnchant->GetContainerObject();
		if(item){
			*refResult = item->GetFormID();
		}
	}

	if(IsConsoleMode())
		Console_Print("GetEnchMenuBaseItem >> (%08x)", *refResult);

	return true;
}

static bool Cmd_GetMapMarkers_Execute(COMMAND_ARGS)
{
	UInt32 inclHidden = 1;
	UInt32 markerType = 0;

	ArrayID arr = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arr;

	if(ExtractArgs(PASS_EXTRACT_ARGS, &inclHidden, &markerType))
	{
		std::vector<TESObjectREFR*> vec;
		MapMenu* mapMenu = (MapMenu*)GetMenuByType(kMenuType_Map);
		BSSimpleList<TESObjectREFR*>* markers = mapMenu ? MapMenu_GetMapMarkers(mapMenu) : NULL;
		for (BSSimpleList<TESObjectREFR*>* cur = markers; cur && cur->m_item; cur = cur->m_pkNext){
			TESObjectREFR* marker = cur->m_item;
			MapMarkerData* markerData = marker->GetExtra()->GetMapMarkerData();
			if (!markerData)
				continue;
			UInt32 isVisible = (markerData->GetFlags() & 1) == 1;
			UInt32 canTravel = (markerData->GetFlags() & 2) == 2;
			if(!markerType || markerType == (UInt32)markerData->GetMarkerType()){
				if ((inclHidden == 0 && isVisible && canTravel) || (inclHidden == 1 && isVisible) || inclHidden == 2){
					//It seems that disabled mapmarkers are considered visible so an extra check is needed
					if(!marker->GetDisabled() || inclHidden == 2){
						vec.push_back(marker);
					}
				}
			}
		}
		//We wanna reverse the array to make it easier to combine with the GetMenuChildXXXValue functions
		std::reverse(vec.begin(), vec.end());
		for (UInt32 i = 0; i < vec.size(); i++) {
			g_ArrayMap.SetElementFormID(arr, (double)i, vec[i]->GetFormID());
		}
	}

	return true;
}

static bool Cmd_UpdateContainerMenu_Execute(COMMAND_ARGS)
{
	// we could check if the container menu is actually open, but Update() will do nothing if it isn't
	ContainerMenu_Update();
	result = 1.0;
	return true;
}

static bool Cmd_UpdateSpellPurchaseMenu_Execute(COMMAND_ARGS)
{
	SpellPurchaseMenu* menu = OBLIVION_CAST(GetMenuByType(kMenuType_SpellPurchase), Menu, SpellPurchaseMenu);
	if (menu) {
		SpellPurchaseMenu_Update(menu);
		result = 1.0;
	}

	return true;
}

static bool Cmd_scrwtf_Execute(COMMAND_ARGS)
{
	return true;
}

#endif

DEFINE_COMMAND(GetActiveMenuMode,
			   returns the code for the menu over which the mouse is positioned,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(GetEnchMenuEnchItem,
			   returns the selected enchantment item,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(GetEnchMenuSoulgem,
			   returns the selected soulgem,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(GetActiveMenuObject,
			   returns the base object from which the active menu is derived,
			   0,
			   1,
			   kParams_OneOptionalInt);

DEFINE_COMMAND(GetActiveMenuRef,
			   returns the ref from which the active menu is derived,
			   0,
			   1,
			   kParams_OneOptionalInt);

DEFINE_COMMAND(GetActiveMenuSelection,
			   returns the selected item in the active menu,
			   0,
			   1,
			   kParams_OneOptionalInt);

DEFINE_COMMAND(GetActiveMenuFilter,
			   returns the filter code for the active menu,
			   0,
			   1,
			   kParams_OneOptionalInt);

DEFINE_COMMAND(IsBarterMenuActive,
			   returns 1 if the barter menu is active,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(GetAlchMenuIngredient,
			   returns the nth ingredient selected in the Alchemy interface,
			   0,
			   1,
			   kParams_OneInt);

DEFINE_COMMAND(GetAlchMenuIngredientCount,
			   returns the count of the nth ingredient selected in the Alchemy interface,
			   0,
			   1,
			   kParams_OneInt);

DEFINE_COMMAND(GetAlchMenuApparatus,
			   returns the nth apparatus selected in the alchemy interface,
			   0,
			   1,
			   kParams_OneInt);

DEFINE_COMMAND(GetContainerMenuView,
			   returns 1 if the player is looking at his own inventory,
			   0,
			   0,
			   NULL);

static ParamInfo kParams_SetAlchMenuApparatus[2] =
{
	{	"int",		 kParamType_Integer,		 0	},
	{	"apparatus", kParamType_InventoryObject, 0	},
};

/*
DEFINE_COMMAND(SetAlchMenuApparatus,
			   sets the apparatus being used for brewing potions,
			   0,
			   2,
			   kParams_SetAlchMenuApparatus);
*/

DEFINE_COMMAND(CloseAllMenus,
			   closes all open menus,
			   0,
			   0,
			   NULL);

static ParamInfo kParams_GetMenuValue[SIZEOF_FMT_STRING_PARAMS + 1] =
{
	FORMAT_STRING_PARAMS,
	{	"menuType",	kParamType_Integer,	0	},
};

DEFINE_COMMAND(GetMenuFloatValue,
			   returns a float value for the specified menu component,
			   0,
			   NUM_PARAMS(kParams_GetMenuValue),
			   kParams_GetMenuValue);

DEFINE_COMMAND(GetMenuStringValue,
			   returns a string value for the specified menu component,
			   0,
			   NUM_PARAMS(kParams_GetMenuValue),
			   kParams_GetMenuValue);

static ParamInfo kParams_SetMenuFloatValue[SIZEOF_FMT_STRING_PARAMS + 2] =
{
	FORMAT_STRING_PARAMS,
	{	"menuType",		kParamType_Integer,	0	},
	{	"new value",	kParamType_Float,	0	},
};

DEFINE_COMMAND(SetMenuFloatValue,
			   sets a float value for the specified menu component,
			   0,
			   NUM_PARAMS(kParams_SetMenuFloatValue),
			   kParams_SetMenuFloatValue);

DEFINE_COMMAND(SetMenuStringValue,
			   sets a string value for the specified menu component,
			   0,
			   NUM_PARAMS(kParams_GetMenuValue),
			   kParams_GetMenuValue);

DEFINE_COMMAND(GetMenuHasTrait,
			   returns 1 if the specified trait exists,
			   0,
			   NUM_PARAMS(kParams_GetMenuValue),
			   kParams_GetMenuValue);

DEFINE_COMMAND(SetButtonPressed,
			   forces a messagebox button press,
			   0,
			   1,
			   kParams_OneInt);

DEFINE_COMMAND(GetActiveUIComponentName,
			   returns the name of the highlighted UI component such as a button,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(GetActiveUIComponentFullName,
			   returns the qualified name of the highlighted UI component,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(GetActiveUIComponentID,
			   returns the ID of the highlighted UI component as defined in the menu XML,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(ClickMenuButton,
			   simulates a mouse click of the specified button,
			   0,
			   NUM_PARAMS(kParams_GetMenuValue),
			   kParams_GetMenuValue);

DEFINE_COMMAND(IsGameMessageBox, returns 1 if a game-generated messagebox is currently displayed, 0, 0, NULL);
DEFINE_COMMAND(GetMessageBoxType, returns the type of the messagebox, 0, 0, NULL);

DEFINE_COMMAND(GetTileTraits, returns an array of traits for the specified UI component, 0, 2, kParams_OneString_OneInt);
DEFINE_COMMAND(GetTileChildren, returns an array of children for the specified UI component, 0, 2, kParams_OneString_OneInt);
DEFINE_COMMAND(PrintTileInfo, debug command for printing traits and values, 0, 2, kParams_OneString_OneInt);

DEFINE_COMMAND(GetMapMenuMarkerName, returns the name of the currently selected map marker, 0, 0, NULL);
DEFINE_COMMAND(GetMapMenuMarkerRef, returns a reference to the currently selected map marker, 0, 0, NULL);

DEFINE_COMMAND(GetBarterItem, returns the active item in a container menu, 0, 0, NULL);
DEFINE_COMMAND(GetBarterItemQuantity, returns the selected quantity of the active item in a container menu, 0, 0, NULL);
DEFINE_COMMAND(GetLastTransactionItem, returns the item most recently bought or sold by the player, 0, 0, NULL);
DEFINE_COMMAND(GetLastTransactionQuantity, returns the quantity of the most recent buy/sell transaction, 0, 0, NULL);

CommandInfo kCommandInfo_GetQMItem =
{
	"GetQMItem", "GetQuantityMenuItem", 0,
	"returns the active item in the quantity menu",
	0, 0, NULL,
	HANDLER(Cmd_GetQuantityMenuItem_Execute), Cmd_Default_Parse,
	NULL, 0
};

CommandInfo kCommandInfo_GetQMCurrent =
{
	"GetQMCurrent", "GetQuantityMenuCurrentQuantity", 0,
	"returns the current quantity in the quantity menu",
	0, 0, NULL,
	HANDLER(Cmd_GetQuantityMenuCurrentQuantity_Execute), Cmd_Default_Parse,
	NULL, 0
};

CommandInfo kCommandInfo_GetQMMaximum =
{
	"GetQMMaximum", "GetQuantityMenuMaximumQuantity", 0,
	"returns the maximum quantity in the quantity menu",
	0, 0, NULL,
	HANDLER(Cmd_GetQuantityMenuMaximumQuantity_Execute), Cmd_Default_Parse,
	NULL, 0
};

CommandInfo kCommandInfo_GetLastUsedSigilStone =
{
	"GetLastUsedSigilStone", "GetLastSS", 0,
	"returns the sigil stone most recently used to enchant an item during the current game session",
	0, 0, NULL,
	HANDLER(Cmd_GetLastUsedSigilStone_Execute), Cmd_Default_Parse,
	NULL, 0
};

CommandInfo kCommandInfo_GetLastSigilStoneEnchantedItem =
{
	"GetLastSigilStoneEnchantedItem", "GetLastSSItem", 0,
	"returns the unenchanted item most recently enchanted with a sigil stone during the current game session",
	0, 0, NULL,
	HANDLER(Cmd_GetLastSigilStoneEnchantedItem_Execute), Cmd_Default_Parse,
	NULL, 0
};

CommandInfo kCommandInfo_GetLastSigilStoneCreatedItem =
{
	"GetLastSigilStoneCreatedItem", "GetLastSSCreated", 0,
	"returns the enchanted item most recently created with a sigil stone during the current game session",
	0, 0, NULL,
	HANDLER(Cmd_GetLastSigilStoneCreatedItem_Execute), Cmd_Default_Parse,
	NULL, 0
};

DEFINE_COMMAND(GetClassMenuSelectedClass, returns the class currently selected by the player in the class menu, 0, 0, NULL);
DEFINE_COMMAND(GetClassMenuHighlightedClass, returns the class currently under the cursor in the class menu, 0, 0, NULL);
DEFINE_COMMAND(GetEnchMenuBaseItem, returns the unenchanted item the player has selected for enchanting, 0, 0, NULL);

DEFINE_COMMAND(PrintActiveTileInfo, a debug command for printing the attributes and children of the current active tile,
			   0, 0, NULL);

static ParamInfo kParams_TwoOptionalInts[2] =
{
	{	"int",	kParamType_Integer,	1	},
	{	"int",	kParamType_Integer,	1	},
};

DEFINE_COMMAND(GetMapMarkers, returns an array of mapmarkers for the current world, 0, 2, kParams_TwoOptionalInts);

DEFINE_COMMAND(scrwtf, testing, 0, 1, kParams_OneQuest);

DEFINE_COMMAND(UpdateContainerMenu, updates list of items displayed in the container menu, 0, 0, NULL);
DEFINE_COMMAND(UpdateSpellPurchaseMenu, updates list of spells displayed in spell purchase menu, 0, 0, NULL);