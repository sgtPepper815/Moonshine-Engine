#pragma once
#include <moon/Core.h>

#include <optional>
#include <utility>
#include <vector>

namespace moon
{

// Typed reference to an object in a HandlePool. The generation detects handles to objects
// that were destroyed, even if their slot is in use again. A default handle is invalid.
template <typename Tag> struct Handle
{
    u32 index = 0;
    u32 generation = 0;

    constexpr bool isValid() const { return generation != 0; }
    constexpr bool operator==(const Handle&) const = default;
};

template <typename T, typename Tag> class HandlePool
{
public:
    Handle<Tag> add(T value)
    {
        u32 index = 0;
        if (m_freeSlots.empty())
        {
            index = static_cast<u32>(m_slots.size());
            m_slots.emplace_back();
        }
        else
        {
            index = m_freeSlots.back();
            m_freeSlots.pop_back();
        }
        m_slots[index].value = std::move(value);
        return {.index = index, .generation = m_slots[index].generation};
    }

    // nullptr if the handle is invalid or stale. Only valid until the next add().
    T* get(Handle<Tag> handle)
    {
        if (handle.index >= m_slots.size())
        {
            return nullptr;
        }
        Slot& slot = m_slots[handle.index];
        return (slot.generation == handle.generation && slot.value) ? &*slot.value : nullptr;
    }

    // Returns the removed object, empty if the handle is invalid or stale.
    std::optional<T> remove(Handle<Tag> handle)
    {
        if (get(handle) == nullptr)
        {
            return std::nullopt;
        }
        return release(handle.index);
    }

    // Removes everything and calls destroy for every object that was still alive.
    template <typename Destroy> void clear(Destroy destroy)
    {
        for (u32 index = 0; index < static_cast<u32>(m_slots.size()); ++index)
        {
            if (!m_slots[index].value)
            {
                continue;
            }
            if (std::optional<T> value = release(index))
            {
                destroy(*value);
            }
        }
    }

    usize size() const { return m_slots.size() - m_freeSlots.size(); }

private:
    struct Slot
    {
        u32 generation = 1;
        std::optional<T> value;
    };

    std::optional<T> release(u32 index)
    {
        Slot& slot = m_slots[index];
        std::optional<T> value = std::move(slot.value);
        slot.value.reset();
        // 0 is reserved for invalid handles.
        slot.generation = (slot.generation == UINT32_MAX) ? 1 : slot.generation + 1;
        m_freeSlots.push_back(index);
        return value;
    }

    std::vector<Slot> m_slots;
    std::vector<u32> m_freeSlots;
};

} // namespace moon
