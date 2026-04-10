#include "EmptyContainerDoubleClick.h"

void EmptyContainerDoubleClick::Install()
{
	REL::Relocation vt{ RE::TESObjectCONT::VTABLE[0] };
	_Activate = vt.write_vfunc(0x37, Activate);
}

bool EmptyContainerDoubleClick::Activate(RE::TESObjectCONT* thiz, RE::TESObjectREFR* a_targetRef, RE::TESObjectREFR* a_activatorRef, std::uint8_t a_arg3, RE::TESBoundObject* a_object, std::int32_t a_targetCount)
{
	static RE::TESObjectREFR* targetRef = nullptr;
	static REL::Relocation<std::uint32_t(*)(RE::TESObjectREFR*, bool a_isViewingContainer, bool a_playable)> GetInventoryItemCount{RELOCATION_ID(19274, 19700)};

	if (a_activatorRef && a_activatorRef->IsPlayerRef()) {
		if (GetInventoryItemCount(a_targetRef, false, true) == 0) {
			if (targetRef == a_targetRef) return _Activate(thiz, a_targetRef, a_activatorRef, a_arg3, a_object, a_targetCount);
			else targetRef = a_targetRef;

			auto* sound = RE::BGSDefaultObjectManager::GetSingleton()->GetObject<RE::BGSSoundDescriptorForm>(
				RE::DEFAULT_OBJECT::kNoActivationSound);
			
			static auto* audio = RE::BSAudioManager::GetSingleton();
			audio->Play(sound);

			static auto* ui = RE::UI::GetSingleton();
			auto* hud = (RE::HUDMenu*)ui->GetMenu(RE::HUDMenu::MENU_NAME).get();
			RE::GFxValue rolloverText;
			hud->root.GetMember("RolloverText", &rolloverText);
			
			rolloverText.SetTextHTML("<TEXTFORMAT INDENT=\"0\" LEFTMARGIN=\"0\" RIGHTMARGIN=\"0\" LEADING=\"5\"><P ALIGN=\"CENTER\"><FONT FACE=\"$EverywhereMediumFont\" SIZE=\"22\" COLOR=\"#FFFFFF\" LETTERSPACING=\"1.000000\" KERNING=\"0\">Click again to open</FONT></P></TEXTFORMAT>");
			
			return false;
		}

		targetRef = nullptr;
	}

	return _Activate(thiz, a_targetRef, a_activatorRef, a_arg3, a_object, a_targetCount);
}
