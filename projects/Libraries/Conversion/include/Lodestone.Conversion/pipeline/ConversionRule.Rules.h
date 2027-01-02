/** @file ConversionRule.Rules.h
 *
 * @author DexrnZacAttack
 * @date 12/26/26
 *
 * @device pyrite
 */

#ifndef LODESTONE_CONVERSIONRULE_RULES_H
#define LODESTONE_CONVERSIONRULE_RULES_H
#include "Lodestone.Conversion/pipeline/ConversionRule.h"

namespace lodestone::conversion::pipeline::rules {
    // clang-format off
    using BlockConversionRule = ConversionRule<
        const level::block::Block *(const block::data::AbstractBlockData *),
        std::unique_ptr<block::data::AbstractBlockData>(const level::block::Block *)
    >;

    using ItemConversionRule = ConversionRule<
        const level::item::Item *(const block::data::AbstractBlockData *), // TODO we can turn this into AbstractConversionData,then make AbstractBlockData derivative
        std::unique_ptr<block::data::AbstractBlockData>(const level::item::Item *)
    >;

    using BlockInstanceConversionRule = ConversionRule<
        bool(const block::data::AbstractBlockData *, level::block::instance::BlockInstance &),
        std::unique_ptr<block::data::AbstractBlockData>(const level::block::instance::BlockInstance *, const block::data::AbstractBlockData *)
    >;

    using ItemInstanceConversionRule = ConversionRule<
        bool(const block::data::AbstractBlockData *, level::item::ItemInstance &),
        std::unique_ptr<block::data::AbstractBlockData>(const level::item::ItemInstance *, const block::data::AbstractBlockData *)
    >;
    // clang-format on
} // namespace lodestone::conversion::pipeline::rules

#endif // LODESTONE_CONVERSIONRULE_RULES_H
