// ==============================================================================
// KittyHook - Complete Fortnite SDK Offsets & Decryptions
// Generated: 2026-12-11 (FortniteClient-Win64-Shipping.exe)
// Build: 44.00-CL-61384392
// Provider: kittyhook.vip
// ==============================================================================

#pragma once

#include <cstdint>

namespace KittyHook::Fortnite::Decrypts
{
    // uworld pointer decode
    
    
    namespace uworld
    {
        inline constexpr bool resolved = true;
    
        inline constexpr std::uint32_t global = 0x1bdd0240;   // rva of the encoded UWorld*
    
        inline constexpr std::uint64_t decode(std::uint64_t stored)   // *(u64*)(image + global) -> UWorld*
        {
            std::uint64_t v = stored;
            v *= 0xa1ead673b74b067full;
            v += 0xa336886803746e49ull;
            return v;
        }
    }

    // gobjects decode
    
    
    namespace gobjects
    {
        inline constexpr bool resolved = true;
    
        // globals
        inline constexpr std::uint32_t table = 0x1bd5c098;
        inline constexpr std::uint32_t count = 0x1bd5c0a4;
    
        // chunking
        inline constexpr std::uint32_t per_chunk = 0x10000;
        inline constexpr std::uint32_t item_size = 0x18;
    
        // uobject
        inline constexpr std::uint32_t internal_index = 0xc;
    
        // item object slot
        inline constexpr std::uint32_t slot_off  = 0x8;
        inline constexpr std::uint64_t slot_mask = 0x3fff00000000;
        inline constexpr std::uint32_t slot_shl  = 3;
        inline constexpr bool slot_verified = true;
    
        inline constexpr std::uint64_t decode_table(std::uint64_t v)   // *(u64*)(image + table) -> chunk table
        {
            v *= 0xa1ead673b74b067full;
            v += 0x2f1dd090bc659965ull;
            return v;
        }
    
        inline constexpr std::uint32_t decode_count(std::uint32_t v)   // *(u32*)(image + count)
        {
            v *= 0x6caa3117u;
            v += 0x6816b8b0u;
            return v;
        }
    
        inline constexpr std::uint32_t decode_index(std::uint32_t v)   // *(u32*)(obj + internal_index)
        {
            v *= 0x6caa3117u;
            v += 0xfc699f0fu;
            return v;
        }
    
        inline constexpr std::uint32_t decode_slot(std::uint32_t v)   // *(u32*)(item + slot_off)
        {
            v *= 0x6caa3117u;
            v += 0x3c26cc1fu;
            return v;
        }
    
        inline constexpr std::uint64_t object(std::uint64_t item0, std::uint32_t slot)   // *(u64*)item, *(u32*)(item + slot_off)
        {
            return ((item0 & slot_mask) | decode_slot(slot)) << slot_shl;
        }
    }

    // fname decode
    
    
    
    namespace fname
    {
        inline constexpr bool resolved = true;
    
        // pool
        inline constexpr std::uint32_t pool      = 0x1bc84d18;
        inline constexpr std::uint32_t chunk_off = 0x10;
    
        // entry header
        inline constexpr std::uint32_t hdr_shift = 1;
        inline constexpr std::uint32_t hdr_mask  = 0x3ff;
        inline constexpr std::uint32_t hdr_xor   = 0x2ad;
        inline constexpr std::uint32_t wide_bit  = 0;   // utf-16 flag
    
        inline constexpr std::uint32_t entry_stride    = 2;   // pool index -> byte offset in block
        inline constexpr std::uint32_t numbered_id_off = 0x6;   // base-name id
        inline constexpr std::uint32_t numbered_size   = 0xa;   // bytes from one entry to the next
        inline constexpr std::uint32_t numbered_num_off = 0x2;   // encoded number; name = base + "_" + (number - 1)
    
        // index
        inline constexpr std::uint32_t index_fallback = 0x84f10bdb;
    
        // cipher state
        inline constexpr std::uint32_t state_mul = 0x1f6d;
        inline constexpr std::uint32_t state_add = 0x37c4a2;
        inline constexpr std::uint32_t state_shr = 10;
        inline constexpr bool          state_not = false;
        inline constexpr std::uint32_t state_rol = 26;   // 0: no rotate term
        inline constexpr bool          state_rol_xor = false;
        inline constexpr std::uint32_t pre_steps = 2;   // steps from the length before the first byte
        inline constexpr std::uint32_t visit_order = 1;   // 0 even then odd, 1 forward, 2 backward, 3 odd then even
        inline constexpr bool          mirror = true;   // the byte read at i lands at n-1-i
    
        // ---- decode ----
        inline std::uint32_t next_state(std::uint32_t s)
        {
            const std::uint32_t t = s * state_mul + state_add;
            std::uint32_t r = t ^ (t >> state_shr);
            if constexpr (state_not) r = ~r;
            if constexpr (state_rol != 0)
            {
                const std::uint32_t q = s ^ ((s << state_rol) | (s >> (32 - state_rol)));
                r = state_rol_xor ? (r ^ q) : (r + q);
            }
            return r;
        }
    
        inline std::uint32_t visit(std::uint32_t n, std::uint32_t k)   // source position visited k-th
        {
            if constexpr (visit_order == 1) return k;
            if constexpr (visit_order == 2) return n - 1 - k;
            if constexpr (visit_order == 3) return k < n / 2 ? 2 * k + 1 : 2 * (k - n / 2);
            return k < (n + 1) / 2 ? 2 * k : 2 * (k - (n + 1) / 2) + 1;
        }
    
        inline std::uint32_t entry_len(std::uint16_t hdr)
        { return ((hdr >> hdr_shift) & hdr_mask) ^ hdr_xor; }
    
        inline bool entry_wide(std::uint16_t hdr) { return ((hdr >> wide_bit) & 1u) != 0; }
    
        inline bool entry_numbered(std::uint16_t hdr)
        { return ((hdr >> hdr_shift) & hdr_mask) == hdr_xor; }
    
        inline std::uint32_t index_of(std::uint32_t raw)   // *(u32*)(obj + name_private)
        {
            if (!raw) return 0;
            std::uint32_t v = raw;
            v = (v * 0x6caa3117);
            v = (v + 0x84f10bdb);
            return v ? v : index_fallback;
        }
    
        inline std::uint32_t number_of(std::uint32_t raw)   // *(u32*)(entry + numbered_num_off)
        {
            std::uint32_t v = raw;
            v = (v * 0x6caa3117);
            v = (v + 0x5e8dc568);
            return v;
        }
    
        inline std::string decode_chars(const std::uint8_t* src,   // entry + 2
                                        std::uint32_t len, bool wide)
        {
            const std::uint32_t nb = wide ? len * 2u : len;
            std::vector<std::uint8_t> dst(nb, 0);
            std::uint32_t st = len;
            for (std::uint32_t k = 0; k < pre_steps; k++) st = next_state(st);
            for (std::uint32_t k = 0; k < nb; k++)
            {
                const std::uint32_t i = visit(nb, k);
                std::uint32_t v = src[i];
                v = (v - (st & 0xFF)) & 0xFF;
                v = (v * 0x15) & 0xFF;
                dst[mirror ? nb - 1 - i : i] = static_cast<std::uint8_t>(v);
                st = next_state(st);
            }
            std::string out;
            out.reserve(len);
            for (std::uint32_t i = 0; i < len; i++)
                out.push_back(static_cast<char>(dst[wide ? i * 2u : i]));
            const auto z = out.find('\0'); if (z != std::string::npos) out.erase(z);
            return out;
        }
    }

    // tagged field pointers
    
    
    namespace fieldptr
    {
        inline constexpr bool resolved = true;
    
        namespace detail
        {
            constexpr std::uint64_t mask(unsigned w) { return w >= 64 ? ~0ull : ((1ull << w) - 1); }
            constexpr std::uint64_t rotl(std::uint64_t v, unsigned n, unsigned w)
            { v &= mask(w); n %= w; return n ? (((v << n) | (v >> (w - n))) & mask(w)) : v; }
            constexpr std::uint64_t sar(std::uint64_t v, unsigned n, unsigned w)
            { v &= mask(w); if (w < 64 && ((v >> (w - 1)) & 1)) v |= ~mask(w); return static_cast<std::uint64_t>(static_cast<std::int64_t>(v) >> n) & mask(w); }
            constexpr std::uint64_t bswap64(std::uint64_t v) { std::uint64_t r = 0; for (int b = 0; b < 8; b++) r = (r << 8) | ((v >> (8 * b)) & 0xFF); return r; }
            constexpr std::uint64_t bswap32(std::uint64_t v) { std::uint64_t r = 0; for (int b = 0; b < 4; b++) r = (r << 8) | ((v >> (8 * b)) & 0xFF); return r; }
        }
    
        inline constexpr std::uint32_t tag_bit = 0;   // set: stored encoded; clear: a plain pointer
    
        constexpr std::uint64_t decode(std::uint64_t v)
        {
            if (!((v >> tag_bit) & 1)) return v;
            std::uint64_t rax = 0, r8 = 0, r10 = 0;
            bool zf = false;
            rax = v;
            r8 = rax;
            r8 = (r8 & 0xFFFFFFFFFFFFFFFEull);
            r10 = 0x3F3DB147FE339346ull;
            r10 = ((r10 + r8) & 0xFFFFFFFFFFFFFFFFull);
            r8 = 0xE108E50EA5993ED6ull;
            r8 = (r8 ^ r10);
            r10 = 0x64F7A50F997E4454ull;
            r10 = ((r10 + r8) & 0xFFFFFFFFFFFFFFFFull);
            zf = (((rax & 0xFFull) & 0x1ull) & 0xFFull) == 0;
            r10 = ((zf) ? rax : r10);
            return r10;
        }
    
        static_assert(decode(0x2F72AC00858CAAC3ull) == 0xF4B05D55BFD74532ull);
        static_assert(decode(0x1894B4FB9FEE91F3ull) == 0x1BD2285CD5396042ull);
        static_assert(decode(0x0123456789ABCDEFull) == 0x065FB8B0BBC4A436ull);
        static_assert(decode(0xFEDCBA9876543211ull) == 0x440A33FE6A9D3FD4ull);
        static_assert(decode(0x5555AAAA3333CCCDull) == 0xDA93640C2E7CA318ull);
        static_assert(decode(0x00007FF012345679ull) == 0x432E79464F7D1BBCull);
        static_assert(decode(0x3AC28E8C51F51505ull) == 0x00007FEA8F2FDAF0ull);
        static_assert(decode(0x3AC28E8C521C74A5ull) == 0x00007FEA8F477D90ull);
        static_assert(decode(0x3AC28E8C521C7075ull) == 0x00007FEA8F4781C0ull);
        static_assert(decode(0x3AC28E8C521C6FC5ull) == 0x00007FEA8F478230ull);
        static_assert(decode(0x3AC28E8C521C6D55ull) == 0x00007FEA8F4782A0ull);
        static_assert(decode(0x3AC28E8C521C6EB5ull) == 0x00007FEA8F478380ull);
        static_assert(decode(0x3AC28E8C521CAD55ull) == 0x00007FEA8F47C2A0ull);
        static_assert(decode(0x3AC28E8C521D1BD5ull) == 0x00007FEA8F47D620ull);
    }

    // player name decode
    
    
    namespace playername
    {
        inline constexpr bool resolved = true;
    
        inline constexpr std::uint32_t name_private = 0x310;   // APlayerState::PlayerNamePrivate, encoded FString
    
        // where the stored name lives
        inline constexpr std::uint32_t table       = 0xa70;   // APlayerState member: pointer to the name table
        inline constexpr std::uint32_t entry_size  = 0x10;
        inline constexpr std::uint32_t entry_text  = 0x8;   // char16_t* within an entry
        inline constexpr std::uint32_t entry_count = 0x10;   // int32, terminator included
    
        // the stream
        inline constexpr std::uint32_t start_mask = 0x3;
        inline constexpr std::uint32_t start_add  = 0x3;
        inline constexpr std::uint32_t char_mask  = 0x7;
        inline constexpr std::uint32_t step       = 0x3;
    
        inline void decode(char16_t* text, std::int32_t count, std::uint8_t index = 0)
        {
            if (count < 2) return;
            const std::uint8_t seed = static_cast<std::uint8_t>(index + static_cast<std::uint8_t>(count) - 1);
            std::uint32_t v = (seed & start_mask) + start_add;
            for (std::int32_t i = 0; i < count - 1; i++, v += step)
                text[i] = static_cast<char16_t>(text[i] + (v & char_mask));
        }
    }

}
