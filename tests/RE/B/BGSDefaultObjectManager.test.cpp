#include "catch2/catch_all.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "RE/Skyrim.h"
#include "REL/REL.h"
#include "SKSE/SKSE.h"

#ifdef GetObject
#	undef GetObject
#endif

namespace
{
	void SetSlot(std::byte* a_storage, std::ptrdiff_t a_initOffset, std::size_t a_idx, RE::TESForm* a_form) noexcept
	{
		std::memcpy(a_storage + 0x20 + a_idx * sizeof(RE::TESForm*), &a_form, sizeof(a_form));
		a_storage[a_initOffset + static_cast<std::ptrdiff_t>(a_idx)] = std::byte{ 1 };
	}

	RE::TESForm* FakeForm(std::uintptr_t a_tag) noexcept
	{
		return reinterpret_cast<RE::TESForm*>(a_tag);
	}
}

TEST_CASE("BGSDefaultObjectManager/RuntimeOffsetsAndIndexMapping")
{
	alignas(16) std::byte storage[0xE00]{};
	auto*                 dobj = reinterpret_cast<RE::BGSDefaultObjectManager*>(storage);

#ifdef ENABLE_SKYRIM_VR
	SECTION("Skyrim VR 1.4.15 uses 369 slots with objectInit at 0xBA8")
	{
		REQUIRE(REL::Module::mock(SKSE::RUNTIME_VR_1_4_15, REL::Module::Runtime::VR, L"SkyrimVR.exe", 0x1000));
		CHECK(RE::BGSDefaultObjectManager::ObjectCount() == 369);
		CHECK(RE::BGSDefaultObjectManager::ObjectInitOffset() == 0xBA8);

		std::memset(storage, 0, sizeof(storage));
		SetSlot(storage, 0xBA8, 3, FakeForm(0x1003));
		SetSlot(storage, 0xBA8, 194, FakeForm(0x1194));
		SetSlot(storage, 0xBA8, 280, FakeForm(0x1280));
		SetSlot(storage, 0xBA8, 363, FakeForm(0x1363));
		SetSlot(storage, 0xBA8, 368, FakeForm(0x1368));

		CHECK(dobj->IsObjectInitialized(RE::DefaultObjectID::kGold));
		CHECK(dobj->GetObject(RE::DefaultObjectID::kGold) != nullptr);
		CHECK(*dobj->GetObject(RE::DefaultObjectID::kGold) == FakeForm(0x1003));
		CHECK(*dobj->GetObject(RE::DefaultObjectID::kKeywordTypeAmmo) == FakeForm(0x1194));
		CHECK(*dobj->GetObject(RE::DefaultObjectID::kImagespaceLoadscreen) == FakeForm(0x1280));
		CHECK(*dobj->GetObject(RE::DefaultObjectID::kModsHelpFormList) == FakeForm(0x1363));
		CHECK(*dobj->GetObject(RE::DefaultObjectID::kVRSettingsWarning) == FakeForm(0x1368));
		REL::Module::reset();
	}
#endif

#ifndef EXCLUSIVE_SKYRIM_VR
	SECTION("Skyrim SE 1.5.97 and AE 1.6.353 use 364 slots with objectInit at 0xB80")
	{
		for (const auto ver : { SKSE::RUNTIME_SSE_1_5_97, SKSE::RUNTIME_SSE_1_6_353 }) {
			const auto rt = ver >= SKSE::RUNTIME_SSE_1_6_317 ? REL::Module::Runtime::AE : REL::Module::Runtime::SE;
			REQUIRE(REL::Module::mock(ver, rt, L"SkyrimSE.exe", 0x1000));
			CHECK(RE::BGSDefaultObjectManager::ObjectCount() == 364);
			CHECK(RE::BGSDefaultObjectManager::ObjectInitOffset() == 0xB80);

			std::memset(storage, 0, sizeof(storage));
			SetSlot(storage, 0xB80, 3, FakeForm(0x2003));
			SetSlot(storage, 0xB80, 188, FakeForm(0x2188));
			SetSlot(storage, 0xB80, 263, FakeForm(0x2263));
			SetSlot(storage, 0xB80, 363, FakeForm(0x2363));

			CHECK(*dobj->GetObject(RE::DefaultObjectID::kGold) == FakeForm(0x2003));
			CHECK(*dobj->GetObject(RE::DefaultObjectID::kKeywordTypeAmmo) == FakeForm(0x2188));
			CHECK(*dobj->GetObject(RE::DefaultObjectID::kImagespaceLoadscreen) == FakeForm(0x2263));
			CHECK(*dobj->GetObject(RE::DefaultObjectID::kModsHelpFormList) == FakeForm(0x2363));
			CHECK(!dobj->IsObjectInitialized(RE::DefaultObjectID::kVRSettingsWarning));
			CHECK(dobj->GetObject(RE::DefaultObjectID::kVRSettingsWarning) == nullptr);
			REL::Module::reset();
		}
	}

	SECTION("Skyrim AE 1.6.629 and 1.6.1170 use 366 slots with objectInit at 0xB90")
	{
		for (const auto ver : { SKSE::RUNTIME_SSE_1_6_629, SKSE::RUNTIME_SSE_1_6_1170 }) {
			REQUIRE(REL::Module::mock(ver, REL::Module::Runtime::AE, L"SkyrimSE.exe", 0x1000));
			CHECK(RE::BGSDefaultObjectManager::ObjectCount() == 366);
			CHECK(RE::BGSDefaultObjectManager::ObjectInitOffset() == 0xB90);

			std::memset(storage, 0, sizeof(storage));
			// Leave 0xB80..0xB8F (objects[364..365]) zeroed to verify objectInit is read from 0xB90.
			SetSlot(storage, 0xB90, 3, FakeForm(0x3003));
			SetSlot(storage, 0xB90, 188, FakeForm(0x3188));
			SetSlot(storage, 0xB90, 263, FakeForm(0x3263));
			SetSlot(storage, 0xB90, 365, FakeForm(0x3365));

			CHECK(dobj->IsObjectInitialized(RE::DefaultObjectID::kGold));
			CHECK(*dobj->GetObject(RE::DefaultObjectID::kGold) == FakeForm(0x3003));
			CHECK(*dobj->GetObject(RE::DefaultObjectID::kKeywordTypeAmmo) == FakeForm(0x3188));
			CHECK(*dobj->GetObject(RE::DefaultObjectID::kImagespaceLoadscreen) == FakeForm(0x3263));
			CHECK(*dobj->GetObject(RE::DefaultObjectID::kModsHelpFormList) == FakeForm(0x3365));
			REL::Module::reset();
		}
	}

	SECTION("Skyrim AE 1.7.99 and 1.7.104 use 372 slots with objectInit at 0xBC0 and remapped indices")
	{
		for (const auto ver : { SKSE::RUNTIME_SSE_1_7_99, SKSE::RUNTIME_SSE_1_7_104 }) {
			REQUIRE(REL::Module::mock(ver, REL::Module::Runtime::AE, L"SkyrimSE.exe", 0x1000));
			CHECK(RE::BGSDefaultObjectManager::ObjectCount() == 372);
			CHECK(RE::BGSDefaultObjectManager::ObjectInitOffset() == 0xBC0);

			std::memset(storage, 0, sizeof(storage));
			// Leave 0xB80..0xBBF (objects[364..371]) zeroed to verify objectInit is read from 0xBC0.
			SetSlot(storage, 0xBC0, 3, FakeForm(0x4003));    // kGold (unchanged)
			SetSlot(storage, 0xBC0, 187, FakeForm(0x4187));  // kHelpManualXBox (unchanged; HMNX inserted at 188)
			SetSlot(storage, 0xBC0, 189, FakeForm(0x4189));  // kKeywordTypeAmmo (188 + 1)
			SetSlot(storage, 0xBC0, 263, FakeForm(0x4263));  // kHelpAttackTarget (262 + 1)
			SetSlot(storage, 0xBC0, 269, FakeForm(0x4269));  // kImagespaceLoadscreen (263 + 6)
			SetSlot(storage, 0xBC0, 368, FakeForm(0x4368));  // kKeywordWeaponMaterialStalhrim (362 + 6)
			SetSlot(storage, 0xBC0, 371, FakeForm(0x4371));  // kModsHelpFormList (363 + 8)

			CHECK(dobj->IsObjectInitialized(RE::DefaultObjectID::kGold));
			CHECK(*dobj->GetObject(RE::DefaultObjectID::kGold) == FakeForm(0x4003));
			CHECK(*dobj->GetObject(RE::DefaultObjectID::kHelpManualXBox) == FakeForm(0x4187));
			CHECK(*dobj->GetObject(RE::DefaultObjectID::kKeywordTypeAmmo) == FakeForm(0x4189));
			CHECK(*dobj->GetObject(RE::DefaultObjectID::kHelpAttackTarget) == FakeForm(0x4263));
			CHECK(*dobj->GetObject(RE::DefaultObjectID::kImagespaceLoadscreen) == FakeForm(0x4269));
			CHECK(*dobj->GetObject(RE::DefaultObjectID::kKeywordWeaponMaterialStalhrim) == FakeForm(0x4368));
			CHECK(*dobj->GetObject(RE::DefaultObjectID::kModsHelpFormList) == FakeForm(0x4371));
			CHECK(!dobj->IsObjectInitialized(RE::DefaultObjectID::kVRSettingsWarning));
			CHECK(dobj->GetObject(RE::DefaultObjectID::kVRSettingsWarning) == nullptr);
			REL::Module::reset();
		}
	}
#endif
}
