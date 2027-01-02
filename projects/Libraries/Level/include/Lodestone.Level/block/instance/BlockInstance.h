//
// Created by DexrnZacAttack on 10/14/25 using zPc-i2.
//
#ifndef LODESTONE_BLOCKSTATE_H
#define LODESTONE_BLOCKSTATE_H

#include "Lodestone.Level/block/BlockRegistry.h"
#include "Lodestone.Level/properties/AbstractProperty.h"
#include "Lodestone.Level/properties/TemplatedProperty.h"

#include <generator>
#include <gtl/phmap.hpp>
#include <string>
#include <utility>

namespace lodestone::level::block {
    class Block;
}

namespace lodestone::level::block::instance {
    using PropertyPair = std::pair<const common::registry::Identifier &, std::shared_ptr<const level::properties::AbstractProperty>>;
    using BlockProperties = map_t<common::registry::Identifier, std::shared_ptr<const level::properties::AbstractProperty>>;

    /** Wraps a block with runtime-modifiable properties */
    class BlockInstance : public lodestone::common::string::StringSerializable {
      public:
        static const BlockProperties EMPTY_PROPERTIES;

        explicit(false) BlockInstance(const Block *block) : m_block(block) {}
        explicit BlockInstance(const common::registry::Identifier *id) : BlockInstance(BlockRegistry::getInstance().getBlock(id)) {}
        BlockInstance() : BlockInstance(BlockRegistry::s_defaultBlock) {}

        BlockInstance(const BlockInstance &) = default;
        BlockInstance &operator=(const BlockInstance &) = default;
        BlockInstance(BlockInstance &&) noexcept = default;
        BlockInstance &operator=(BlockInstance &&) noexcept = default;
        ~BlockInstance() override = default;

        std::generator<PropertyPair> properties() const;

        bool propertiesEmpty() const noexcept;
        std::size_t propertyCount() const noexcept;

        virtual bool hasProperty(const common::registry::Identifier &id) const;
        virtual std::shared_ptr<const level::properties::AbstractProperty> getProperty(const common::registry::Identifier &id) const;
        virtual void setProperty(const common::registry::Identifier &id, std::shared_ptr<const level::properties::AbstractProperty> property);

        template <typename T>
            requires(!std::convertible_to<T, std::shared_ptr<const level::properties::AbstractProperty>>)
        void setProperty(const common::registry::Identifier &id, T property) {
            setProperty(id, std::static_pointer_cast<const level::properties::AbstractProperty>(
                                std::make_shared<properties::TemplatedProperty<std::decay_t<T>>>(std::forward<T>(property))));
        }

        virtual std::shared_ptr<const level::properties::AbstractProperty> operator[](const common::registry::Identifier &id) const;

        const Block *getBlock() const { return m_block; }

        bool operator==(const BlockInstance &b) const;

        std::string toString() const override {
            if (this->m_block)
                return std::format("BlockInstance[block={}]", m_block->getID()->getString());

            return "BlockInstance";
        };

      private:
        const Block *m_block;
        std::shared_ptr<BlockProperties> m_properties = nullptr;
    };

    inline const BlockProperties BlockInstance::EMPTY_PROPERTIES{};
} // namespace lodestone::level::block::instance

#endif // LODESTONE_BLOCKSTATE_H