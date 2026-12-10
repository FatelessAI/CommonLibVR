#include "RE/B/BGSDefaultObjectManager.h"

using namespace REL;

namespace RE
{
	namespace
	{
		constexpr auto kInvalid = (std::numeric_limits<std::size_t>::max)();

		inline std::size_t MapIndex(std::underlying_type_t<DefaultObjectID> a_idx) noexcept
		{
			if (a_idx <= std::to_underlying(DefaultObjectID::kKeywordActivatorFurnitureNoPlayer)) {
				return a_idx;
			}
			std::size_t result;
			if SKYRIM_REL_CONSTEXPR (Module::IsVR()) {
#if defined(SKYRIM_CROSS_VR)
				result = (0xFFFF0000 & a_idx) >> 16;
#else
				result = 0x0000FFFF & a_idx;
#endif
				return result ? result : kInvalid;
			}
			result = 0x0000FFFF & a_idx;
			if (!result) {
				return kInvalid;
			}
			const auto ver = Module::get().version();
			if (ver >= SKSE::RUNTIME_SSE_1_7_99) {
				if (result >= 363) {
					// 1.6.629+ inserted HMCC/HMAE before MHFL (+2);
					// 1.7.99+ also inserted HMNX (+1 at 188) and 5 Switch help entries (+5 at 264..268).
					result += 8;
				} else if (result >= 263) {
					result += 6;
				} else if (result >= 188) {
					result += 1;
				}
			} else if (ver >= SKSE::RUNTIME_SSE_1_6_629) {
				if (result >= 363) {
					// 1.6.629+ inserted kHelpManualInstalledContent (363) and
					// kHelpManualInstalledContentAE (364) before kModsHelpFormList (365).
					result += 2;
				}
			}
			return result;
		}
	}

	TESForm** BGSDefaultObjectManager::GetObject(DefaultObjectID a_object) noexcept
	{
		auto idx = MapIndex(std::to_underlying(a_object));
		if (idx == kInvalid) {
			return nullptr;
		}
		assert(idx < ObjectCount());
		return IsObjectInitialized(idx) ?
		           &(&RelocateMember<TESForm*>(this, 0x20, 0x20))[idx] :
		           nullptr;
	}

	bool BGSDefaultObjectManager::IsObjectInitialized(DefaultObjectID a_object) const noexcept
	{
		const auto idx = MapIndex(std::to_underlying(a_object));
		return idx != kInvalid && IsObjectInitialized(idx);
	}

	bool BGSDefaultObjectManager::SupportsVR(DefaultObjectID a_object) noexcept
	{
		auto idx = std::to_underlying(a_object);
		return idx <= std::to_underlying(DefaultObjectID::kKeywordActivatorFurnitureNoPlayer) || idx & 0xFFFF0000;
	}

	bool BGSDefaultObjectManager::SupportsSE(DefaultObjectID a_object) noexcept
	{
		return (std::to_underlying(a_object) & 0x0000FFFF) || a_object != DefaultObjectID::kWerewolfSpell;
	}

	bool BGSDefaultObjectManager::SupportsCurrentRuntime(DefaultObjectID a_object) noexcept
	{
		return MapIndex(std::to_underlying(a_object)) != kInvalid;
	}
}
