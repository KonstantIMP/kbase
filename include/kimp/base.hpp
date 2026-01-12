#pragma once


#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <format>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>


namespace kimp {


namespace _private {


template <std::uint64_t N>
concept PowOfTwo = (N > 0) && ((N & (N - 1)) == 0);

template <std::uint64_t A, std::uint64_t B>
concept LEQ = A <= B;


static constexpr std::uint16_t LOOKUP_UNDEFINED = ((std::uint16_t)std::numeric_limits<std::uint8_t>::max()) + 1;

template <std::uint16_t N, std::array<char, N> ALPHABET>
consteval std::array<std::uint16_t, 256> build_lookup() {
    std::array<std::uint16_t, 256> lookup;
    lookup.fill(LOOKUP_UNDEFINED);

    for (std::uint16_t i {0}; i < N; i++) {
        lookup[static_cast<std::uint16_t>(ALPHABET[i])] = i;
    }

    return lookup;
}


} // namespace _private


template <std::uint16_t N, std::array<char, N> ALPHABET, char PADDING> requires _private::PowOfTwo<N> && _private::LEQ<N, 256> && _private::LEQ<2, N>
class BaseN {
public:

    static std::string encode(const std::string& data) {
        return encode(data.c_str(), data.length());
    }
    
    static std::string encode(const char * data, std::size_t len) {
        return encode(reinterpret_cast<const std::uint8_t *>(data), len);
    }

    static std::string encode(const std::uint8_t * data, std::size_t len) {
        std::string res;
        res.reserve(len * 8 / BLOCK_SIZE + ENCODED_STRING_MULTIPLICITY);

        std::uint8_t remains = 0x00;
        std::uint8_t remains_size = 0;

        for (const std::uint8_t * ch = data; ch != data + len; ch++) {
            std::uint8_t taken = 0;

            if (remains_size) {
                std::uint8_t next_char = 0;
                next_char |= (remains << (BLOCK_SIZE - remains_size));
                next_char |= (*ch >> (8 - (BLOCK_SIZE - remains_size)));

                res += ALPHABET[next_char];
                taken += (BLOCK_SIZE - remains_size);
            }

            while (8 - taken >= BLOCK_SIZE) {
                std::uint8_t next_char = 0;
                next_char |= *ch << taken;
                next_char >>= (8 - BLOCK_SIZE);

                res += ALPHABET[next_char];
                taken += BLOCK_SIZE;
            }

            remains_size = 8 - taken;
            remains = *ch & (0xff >> taken);
        }

        if (remains_size) {
            std::uint8_t next_char = 0;
            next_char |= (remains << (BLOCK_SIZE - remains_size));

            res += ALPHABET[next_char];
        }

        if (PADDING) {
            while (res.length() % ENCODED_STRING_MULTIPLICITY) {
                res += PADDING;
            }
        }

        return res;
    }

    static std::string decode_string(const std::string& encoded) {
        std::vector<std::uint8_t> decoded_bytes = decode(encoded);
        return std::string { decoded_bytes.begin(), decoded_bytes.end() };
    }

    static std::vector<std::uint8_t> decode(const std::string& encoded) {
        std::vector<std::uint8_t> result;
        result.reserve(encoded.size() * 8 / BLOCK_SIZE);

        auto lookup = [] (char ch) {
            if (ALPHABET_LOOKUP[static_cast<std::uint8_t>(ch)] == _private::LOOKUP_UNDEFINED) {
                throw std::invalid_argument(std::format("Got undefined for Base{} encoded sequence char - '{}'", N, ch));
            }
            return static_cast<std::uint8_t>(ALPHABET_LOOKUP[static_cast<std::uint8_t>(ch)]);
        };

        std::uint8_t next_byte = 0;
        std::uint8_t filled = 0;

        for (char ch : encoded) {
            if (ch == PADDING) break;

            std::uint8_t bytes = lookup(ch);
            std::uint8_t taken = 0;

            if (filled) {
                std::uint8_t to_take = std::min(BLOCK_SIZE, (std::uint8_t)(8 - filled));

                next_byte <<= to_take;
                next_byte |= (bytes >> (BLOCK_SIZE - to_take));
                filled += to_take;
                taken += to_take;
            }

            if (filled == 8) {
                result.push_back(next_byte);

                next_byte = 0;
                filled = 0;
            }

            if (taken < BLOCK_SIZE) {
                std::uint8_t to_take = BLOCK_SIZE - taken;

                next_byte = bytes & (0xff >> (8 - to_take));
                filled = to_take;
            }
        }

        if (filled == 8) {
            result.push_back(next_byte);
        }

        return result;
    }

private:
    static constexpr std::array<std::uint16_t, 256> ALPHABET_LOOKUP = _private::build_lookup<N, ALPHABET>();
    
    static constexpr std::uint8_t BLOCK_SIZE = std::bit_width(N) - 1;
    static constexpr std::uint8_t ENCODED_STRING_MULTIPLICITY = std::lcm(BLOCK_SIZE, 8) / BLOCK_SIZE;
};


using Base64 = BaseN<64, std::array<char, 64> { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '/' }, '='>;
using Base64NoPadding = BaseN<64, std::array<char, 64> { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '/' }, '\0'>;
using Base64URL = BaseN<64, std::array<char, 64> { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '-', '_' }, '\0'>;

using Base32 = BaseN<32, std::array<char, 32> { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', '2', '3', '4', '5', '6', '7' }, '='>;
using Base32HEX = BaseN<32, std::array<char, 32> { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V' }, '=' >;

using Base16 = BaseN<16, std::array<char, 16> { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F' }, '\0'>;


}
