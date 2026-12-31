//
// Created by DexrnZacAttack on 10/14/25 using zPc-i2.
//
#include "Lodestone.Level/block/instance/BlockInstance.h"

#include "Lodestone.Level/properties/TemplatedProperty.h"

#include <memory>

namespace lodestone::level::block::instance {

    std::generator<PropertyPair> BlockInstance::properties() const {
        if (m_properties) {
            for (const auto &[id, prop] : *m_properties) {
                co_yield {id, prop};
            }
        }

        if (m_block && m_block->definition) {
            for (const auto &[id, prop] : m_block->definition->defaultProperties) {
                if (!m_properties || !m_properties->contains(id)) {
                    co_yield {id, prop};
                }
            }
        }
    }

    bool BlockInstance::hasProperty(const common::registry::Identifier &id) const {
        if (m_properties && m_properties->contains(id))
            return true;

        return m_block && m_block->definition && m_block->definition->defaultProperties.contains(id);
    }
    bool BlockInstance::propertiesEmpty() const noexcept {
        return (!m_properties || m_properties->empty()) && (!m_block || !m_block->definition || m_block->definition->defaultProperties.empty());
    }

    std::size_t BlockInstance::propertyCount() const noexcept {
        const auto *defaults = (m_block && m_block->definition) ? &m_block->definition->defaultProperties : nullptr;

        std::size_t ct = defaults ? defaults->size() : 0;
        if (m_properties) {
            for (const auto &id : *m_properties | std::views::keys) {
                if (!defaults || !defaults->contains(id)) {
                    ++ct;
                }
            }
        }
        return ct;
    }

    std::shared_ptr<const level::properties::AbstractProperty> BlockInstance::getProperty(const common::registry::Identifier &id) const {
        if (m_properties)
            if (const auto it = m_properties->find(id); it != m_properties->end())
                return it->second;

        if (m_block && m_block->definition) {
            if (const auto it = m_block->definition->defaultProperties.find(id); it != m_block->definition->defaultProperties.end())
                return it->second;
        }

        return nullptr;
    }

    void BlockInstance::setProperty(const common::registry::Identifier &id, const std::shared_ptr<const level::properties::AbstractProperty> property) {
        if (!m_properties) {
            m_properties = std::make_shared<BlockProperties>();
        } else if (m_properties.use_count() > 1) {
            m_properties = std::make_shared<BlockProperties>(*m_properties);
        }

        m_properties->insert_or_assign(id, property);
    }

    std::shared_ptr<const level::properties::AbstractProperty> BlockInstance::operator[](const common::registry::Identifier &id) const { return getProperty(id); }

    bool BlockInstance::operator==(const BlockInstance &b) const {
        if (m_block != b.m_block)
            return false;
        if (m_properties == b.m_properties)
            return true;
        if (propertyCount() != b.propertyCount())
            return false;

        return std::ranges::all_of(properties(), [&b](const auto &entry) {
            const auto &[id, prop] = entry;

            const auto o = b.getProperty(id);
            if (!o)
                return false;

            return prop == o || (prop && *prop == *o);
        });
    }
} // namespace lodestone::level::block::instance