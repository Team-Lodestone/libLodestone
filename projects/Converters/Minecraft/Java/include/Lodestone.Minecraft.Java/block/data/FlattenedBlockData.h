//
// Created by DexrnZacAttack on 10/18/25 using zPc-i2.
//
#ifndef LODESTONE_FLATTENEDBLOCKDATA_H
#define LODESTONE_FLATTENEDBLOCKDATA_H
#include <variant>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include <Lodestone.Common/registry/Identifier.h>
#include <Lodestone.Common/safety/Safety.h>

#include <Lodestone.Conversion/block/data/AbstractBlockData.h>
#include <ranges>

namespace lodestone::minecraft::java::block::data {
    class FlattenedBlockData final : public conversion::block::data::AbstractBlockData {
      public:
        class BlockState {
            using props_t = map_t<std::string, std::string>;
            using prop_t = std::pair<std::string, std::string>;

            std::string m_id; // TODO we need owning Identifier mannnnn
            props_t m_properties{};

          public:
            std::string_view id() const noexcept { return m_id; }
            const props_t &properties() { return m_properties; }

            enum class ParseError { IncompletePropsArray, Malformed, MissingKVDelimiter, MultipleKVDelimiters, EmptyKV, NoId };

            static common::safety::Result<BlockState, ParseError> parse(const std::string_view &str, bool strict = false) {
                using namespace lodestone::common::util::string;

                // NOTE im sure not perfect but should work for now.
                // once we have revamped Identifier we can use its parser for id...
                BlockState result;

                const int psIdx = str.find('[');
                const int peIdx = str.rfind(']');
                const int idEndIdx = psIdx;

                if (psIdx == std::string_view::npos && peIdx == std::string_view::npos) {
                    // we have no props to check, fast path to return just empty state
                    result.m_id = std::string(str);

                    return result;
                }
                // if we pass above block, we check for incomplete array
                if (peIdx == std::string_view::npos || psIdx == std::string_view::npos) {
                    return std::unexpected(ParseError::IncompletePropsArray);
                }

                if (psIdx >= peIdx) { // e.g. garbage:trash][
                    return std::unexpected(ParseError::Malformed);
                }

                std::string_view arr = str.substr(psIdx + 1, peIdx - psIdx - 1);
                result.m_id = std::string(str.substr(0, idEndIdx));

                if (isEmptyOrWhitespace(result.m_id)) {
                    return std::unexpected(ParseError::NoId);
                }

                std::optional<ParseError> err;
                auto rp = arr | std::views::split(',')                                                                    // split by comma
                          | std::views::transform([&](auto &&r) { return trim(std::string_view(r)); })                    // trim spaces
                          | std::views::filter([](const std::string_view pair) { return !isEmptyOrWhitespace(pair); })    // nuke empty entries
                          | std::views::transform([](auto &&s) -> lodestone::common::safety::Result<prop_t, ParseError> { // the transformation
                                std::string_view sv(s);

                                const auto idx = sv.find('=');
                                if (idx == std::string_view::npos) {
                                    return std::unexpected(ParseError::MissingKVDelimiter);
                                }

                                if (sv.find('=', idx + 1) != std::string_view::npos) {
                                    return std::unexpected(ParseError::MultipleKVDelimiters);
                                }

                                auto k = trim(sv.substr(0, idx));
                                auto v = trim(sv.substr(idx + 1));

                                if (isEmptyOrWhitespace(k) || isEmptyOrWhitespace(v)) {
                                    return std::unexpected(ParseError::EmptyKV);
                                }

                                return prop_t{k, v};
                            }) |
                          std::views::take_while([&](const auto &res) { // if we're strict, we will die here.
                              if (!res && strict) {
                                  err = res.error();
                                  return false;
                              }

                              return true;
                          }) |
                          std::views::filter([](const auto &res) { return res.has_value(); }) // filter by only valid ones
                          | std::views::transform([](const auto &res) { return *res; });      // get underlying

                if (err && strict) { // if strict then we die here if err
                    return std::unexpected(*err);
                }

                // move properities
                for (const auto &[k, v] : rp) {
                    result.m_properties.emplace(k, v);
                }

                return result;
            }

            static lodestone::common::safety::Result<BlockState, ParseError> fromData(const FlattenedBlockData &data) { return parse(data.m_state); }
        };

        explicit constexpr FlattenedBlockData(const std::string &id) : m_state(id) {}

        constexpr const std::string &state() const { return this->m_state; };

        static constexpr const lodestone::common::registry::Identifier *TYPE = &identifiers::FLATTENED_BLOCK_DATA;
        constexpr const lodestone::common::registry::Identifier *getTypeIdentifier() const override { return TYPE; }

        constexpr std::string_view id() const noexcept {
            const auto pos = m_state.find('[');
            return pos == std::string_view::npos ? std::string_view(m_state) : std::string_view(m_state).substr(0, pos);
        }

        constexpr size_t hash() const override {
            return std::hash<std::string>()(m_state) ^ (std::hash<const lodestone::common::registry::Identifier *>()(getTypeIdentifier()) << 8);
        }

        bool equals(const AbstractBlockData *rhs) const override;

        constexpr std::string toString() const override { return std::format("FlattenedBlockData[id={}]", m_state); };

      private:
        const std::string m_state;
    };
} // namespace lodestone::minecraft::java::block::data

#endif // LODESTONE_FLATTENEDBLOCKDATA_H