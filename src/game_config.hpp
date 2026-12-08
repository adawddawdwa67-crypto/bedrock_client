// C++20, header only, target: Minecraft Bedrock game process (x64)
#pragma once
#include <windows.h>
#include <psapi.h>
#include <array>
#include <cstdint>
#include <optional>

namespace cfg {

// Set to false to skip the exe-name check entirely (DLL then loads into any process it is injected into).
inline constexpr bool process_check_enabled = true;

// Allowed game exe names. Source: Minecraft.Windows.exe is the stock Bedrock name,
// any other name your launcher uses is UNKNOWN, add it here after reading the DebugView log.
inline constexpr std::array<const wchar_t*, 1> allowed_exes = {
    L"Minecraft.Windows.exe",
};

// Every value is RVA from the exe base. "set == false" means unknown, which is not the same as zero.
struct Rva {
    bool set = false;
    std::uintptr_t value = 0;
};

// Build this table was taken from: UNSET (no dump provided yet)
inline constexpr Rva client_instance{};
inline constexpr Rva local_player{};
inline constexpr Rva hit_result{};
inline constexpr Rva entity_list{};
inline constexpr Rva rotation_field{};

inline std::optional<std::uintptr_t> resolve(const Rva& r) {
    if (!r.set) return std::nullopt;
    MODULEINFO mi{};
    HMODULE base = GetModuleHandleW(nullptr);
    if (!GetModuleInformation(GetCurrentProcess(), base, &mi, sizeof(mi))) return std::nullopt;
    if (r.value >= mi.SizeOfImage) return std::nullopt;
    return reinterpret_cast<std::uintptr_t>(mi.lpBaseOfDll) + r.value;
}

}  // namespace cfg
