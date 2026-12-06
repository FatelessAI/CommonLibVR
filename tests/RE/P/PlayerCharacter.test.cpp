#include "catch2/catch_all.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "RE/Skyrim.h"
#include "REL/REL.h"
#include "SKSE/SKSE.h"

namespace
{
	std::ptrdiff_t ByteOffset(const void* a_base, const void* a_member) noexcept
	{
		return reinterpret_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(a_base);
	}
}

TEST_CASE("PlayerCharacter/RuntimeDataOffsets")
{
	alignas(16) std::byte storage[0x1300]{};
	auto*                 player = reinterpret_cast<RE::PlayerCharacter*>(storage);

#ifdef ENABLE_SKYRIM_VR
	SECTION("Skyrim VR 1.4.15 uses the VR anchor")
	{
		REQUIRE(REL::Module::mock(SKSE::RUNTIME_VR_1_4_15, REL::Module::Runtime::VR, L"SkyrimVR.exe", 0x1000));
		CHECK(RE::PlayerCharacter::PlayerRuntimeOffset(0x3D8, 0x9C8, 0x3E0) == 0x9C8);
		CHECK(RE::PlayerCharacter::PlayerRuntimeOffset(0x598, 0xB88, 0x5A0) == 0xB88);
		CHECK(RE::PlayerCharacter::PlayerRuntimeOffset(0xBD8, 0x12D0, 0xBE0) == 0x12D0);
		CHECK(ByteOffset(player, player->AsBGSActorCellEventSource()) == 0x2E8);
		CHECK(ByteOffset(player, player->AsBGSActorDeathEventSource()) == 0x340);
		CHECK(ByteOffset(player, player->AsPositionPlayerEventSource()) == 0x398);
		constexpr std::uint32_t handle = 1;
		std::memcpy(storage + 0xE8C, &handle, sizeof(handle));
		CHECK(player->HasActorDoingCommand());
		REL::Module::reset();
	}
#endif
	// A VR-only build makes REL::Module::IsVR() a compile-time true, so PlayerRuntimeOffset always takes
	// the VR anchor there and a mocked SE/AE runtime cannot reach the version selection below. Such a
	// build never loads into SE or AE, so these sections only apply to builds that can.
#ifndef EXCLUSIVE_SKYRIM_VR
	SECTION("Skyrim SE 1.5.97 uses the SE anchor")
	{
		REQUIRE(REL::Module::mock(SKSE::RUNTIME_SSE_1_5_97, REL::Module::Runtime::SE, L"SkyrimSE.exe", 0x1000));
		CHECK(RE::PlayerCharacter::PlayerRuntimeOffset(0x3D8, 0x9C8, 0x3E0) == 0x3D8);
		CHECK(ByteOffset(player, player->AsBGSActorCellEventSource()) == 0x2D0);
		CHECK(ByteOffset(player, player->AsBGSActorDeathEventSource()) == 0x328);
		CHECK(ByteOffset(player, player->AsPositionPlayerEventSource()) == 0x380);
		CHECK(ByteOffset(player, player->AsMenuOpenCloseEventSink()) == 0x2B0);
		CHECK(ByteOffset(player, player->AsTESTrackedStatsEventSink()) == 0x2C8);
		constexpr std::uint32_t handle = 1;
		std::memcpy(storage + 0x894, &handle, sizeof(handle));
		std::memcpy(storage + 0x8C8, &handle, sizeof(handle));
		CHECK(player->HasActorDoingCommand());
		CHECK(player->IsGrabbing());
#	ifndef ENABLE_SKYRIM_VR
		CHECK(ByteOffset(player, player->GetTintList()) == 0xB10);
#	endif
		REL::Module::reset();
	}
	SECTION("Skyrim AE 1.6.1170 uses the AE anchor")
	{
		REQUIRE(REL::Module::mock(SKSE::RUNTIME_SSE_1_6_1170, REL::Module::Runtime::AE, L"SkyrimSE.exe", 0x1000));
		CHECK(RE::PlayerCharacter::PlayerRuntimeOffset(0x3D8, 0x9C8, 0x3E0) == 0x3E0);
		CHECK(RE::PlayerCharacter::PlayerRuntimeOffset(0x570, 0xB60, 0x578) == 0x578);
		CHECK(ByteOffset(player, player->AsBGSActorCellEventSource()) == 0x2D8);
		CHECK(ByteOffset(player, player->AsBGSActorDeathEventSource()) == 0x330);
		CHECK(ByteOffset(player, player->AsPositionPlayerEventSource()) == 0x388);
		CHECK(ByteOffset(player, player->AsMenuOpenCloseEventSink()) == 0x2B8);
		CHECK(ByteOffset(player, player->AsTESTrackedStatsEventSink()) == 0x2D0);
		constexpr std::uint32_t handle = 1;
		std::memcpy(storage + 0x89C, &handle, sizeof(handle));
		std::memcpy(storage + 0x8D0, &handle, sizeof(handle));
		CHECK(player->HasActorDoingCommand());
		CHECK(player->IsGrabbing());
#	ifndef ENABLE_SKYRIM_VR
		CHECK(ByteOffset(player, player->GetTintList()) == 0xB18);
#	endif
		REL::Module::reset();
	}
	SECTION("Skyrim 1.7.99 and 1.7.104 sit 0x8 above the AE anchor")
	{
		REQUIRE(REL::Module::mock(SKSE::RUNTIME_SSE_1_7_99, REL::Module::Runtime::AE, L"SkyrimSE.exe", 0x1000));
		CHECK(RE::PlayerCharacter::PlayerRuntimeOffset(0x3D8, 0x9C8, 0x3E0) == 0x3E8);
		CHECK(RE::PlayerCharacter::PlayerRuntimeOffset(0x570, 0xB60, 0x578) == 0x580);
		CHECK(RE::PlayerCharacter::PlayerRuntimeOffset(0x598, 0xB88, 0x5A0) == 0x5A8);
		CHECK(ByteOffset(player, player->AsBGSActorCellEventSource()) == 0x2E0);
		CHECK(ByteOffset(player, player->AsBGSActorDeathEventSource()) == 0x338);
		CHECK(ByteOffset(player, player->AsPositionPlayerEventSource()) == 0x390);
		// The four pre-1.7.99 BSTEventSink bases precede the new BSSystemEvent sink at 0x2D8.
		CHECK(ByteOffset(player, player->AsMenuOpenCloseEventSink()) == 0x2B8);
		CHECK(ByteOffset(player, player->AsTESTrackedStatsEventSink()) == 0x2D0);
		constexpr std::uint32_t handle = 1;
		std::memcpy(storage + 0x8A4, &handle, sizeof(handle));
		std::memcpy(storage + 0x8D8, &handle, sizeof(handle));
		CHECK(player->HasActorDoingCommand());
		CHECK(player->IsGrabbing());
#	ifndef ENABLE_SKYRIM_VR
		CHECK(ByteOffset(player, player->GetTintList()) == 0xB20);
		auto* dummyOverlay = reinterpret_cast<RE::BSTArray<RE::TintMask*>*>(storage + 0x100);
		std::memcpy(storage + 0xB38, &dummyOverlay, sizeof(dummyOverlay));
		CHECK(player->GetTintList() == dummyOverlay);
#	endif
		REL::Module::reset();
		REQUIRE(REL::Module::mock(SKSE::RUNTIME_SSE_1_7_104, REL::Module::Runtime::AE, L"SkyrimSE.exe", 0x1000));
		CHECK(RE::PlayerCharacter::PlayerRuntimeOffset(0xBD8, 0x12D0, 0xBE0) == 0xBE8);
		CHECK(ByteOffset(player, player->AsBGSActorCellEventSource()) == 0x2E0);
		CHECK(ByteOffset(player, player->AsBGSActorDeathEventSource()) == 0x338);
		CHECK(ByteOffset(player, player->AsPositionPlayerEventSource()) == 0x390);
		REL::Module::reset();
	}
#endif
}
