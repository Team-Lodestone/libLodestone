//
// Created by DexrnZacAttack on 10/14/25 using zPc-i2.
//
#ifndef LODESTONE_BLOCKSTATE_H
#define LODESTONE_BLOCKSTATE_H

#include "Lodestone.Level/block/BlockRegistry.h"
#include "Lodestone.Level/properties/AbstractProperty.h"
#include <gtl/phmap.hpp>
#include <string>
#include <utility>

namespace lodestone::level::block {
    class Block;
}

namespace lodestone::level::block::instance {
    using BlockProperties = map_t<common::registry::Identifier, level::properties::AbstractProperty *>;

    /** Wraps a block with runtime-modifiable properties */
    class BlockInstance
        : public lodestone::common::string::StringSerializable {
      public:
        static const map_t<common::registry::Identifier, level::properties::AbstractProperty *>
            EMPTY_PROPERTIES;

        explicit(false) BlockInstance(const Block *block) : m_block(block) {};

        BlockInstance(const BlockInstance& other)
    : m_block(other.m_block),
      m_properties(other.m_properties ? new BlockProperties(*other.m_properties) : nullptr) {}

        BlockInstance& operator=(const BlockInstance& other) {
            if (this != &other) {
                m_block = other.m_block;
                if (other.m_properties) {
                    if (m_properties) {
                        *m_properties = *other.m_properties;
                    } else {
                        m_properties = new BlockProperties(*other.m_properties);
                    }
                } else {
                    delete m_properties;
                    m_properties = nullptr;
                }
            }
            return *this;
        }

        BlockInstance(BlockInstance&& other) noexcept
            : m_block(other.m_block),
              m_properties(std::exchange(other.m_properties, nullptr)) {}

        BlockInstance& operator=(BlockInstance&& other) noexcept {
            if (this != &other) {
                delete m_properties;
                m_block = other.m_block;
                m_properties = std::exchange(other.m_properties, nullptr);
            }
            return *this;
        }

        ~BlockInstance() override {
            delete m_properties;
        }

        explicit BlockInstance(const common::registry::Identifier *id)
            : BlockInstance(BlockRegistry::getInstance().getBlock(id)) {};

        BlockInstance() : BlockInstance(BlockRegistry::s_defaultBlock) {}

        const map_t<common::registry::Identifier, level::properties::AbstractProperty *> &
        getProperties() const;

        virtual bool hasProperty(const common::registry::Identifier &id) const;

        virtual const level::properties::AbstractProperty *
        getProperty(const common::registry::Identifier &id) const;

        const Block *getBlock() const { return m_block; }

        virtual void setProperty(const common::registry::Identifier &id,
                                 level::properties::AbstractProperty *property);

        virtual const level::properties::AbstractProperty *
        operator[](const common::registry::Identifier &id) const;

        bool operator==(const BlockInstance &b) const {
            return m_block == b.m_block && m_properties == b.m_properties;
        }

        std::string toString() const override {
            if (this->m_block)
                return std::format("BlockInstance[block={}]",
                                   m_block->getID()->getString());

            return "BlockInstance";
        };

      private:
        const Block *m_block;
        BlockProperties *m_properties =
            nullptr;
    };
} // namespace lodestone::level::block::properties

#endif // LODESTONE_BLOCKSTATE_H