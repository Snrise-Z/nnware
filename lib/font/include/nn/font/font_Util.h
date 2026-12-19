#pragma once

namespace nn::font::detail {

class RuntimeTypeInfo {
public:
    const RuntimeTypeInfo* m_ParentTypeInfo;

    explicit RuntimeTypeInfo(const RuntimeTypeInfo* parent) : m_ParentTypeInfo(parent) {}
    bool IsDerivedFrom(const RuntimeTypeInfo*) const;
};

}  // namespace nn::font::detail

// todo: figure out where to put this
#define NN_RUNTIME_TYPEINFO_BASE()                                                                 \
    static const nn::font::detail::RuntimeTypeInfo* GetRuntimeTypeInfoStatic() {                   \
        static const nn::font::detail::RuntimeTypeInfo s_TypeInfo(nullptr);                        \
        return &s_TypeInfo;                                                                        \
    }                                                                                              \
                                                                                                   \
    virtual const nn::font::detail::RuntimeTypeInfo* GetRuntimeTypeInfo() const {                  \
        return GetRuntimeTypeInfoStatic();                                                         \
    }

#define NN_RUNTIME_TYPEINFO(BASE)                                                                  \
    static const nn::font::detail::RuntimeTypeInfo* GetRuntimeTypeInfoStatic() {                   \
        static const nn::font::detail::RuntimeTypeInfo s_TypeInfo(                                 \
            BASE::GetRuntimeTypeInfoStatic());                                                     \
        return &s_TypeInfo;                                                                        \
    }                                                                                              \
                                                                                                   \
    virtual const nn::font::detail::RuntimeTypeInfo* GetRuntimeTypeInfo() const {                  \
        return GetRuntimeTypeInfoStatic();                                                         \
    }

namespace nn::font {

/// Returns whether the runtime type information of obj derives from DerivedType.
///
/// The original keeps this helper out of line, so the runtime type information lookup is not
/// duplicated at every call site.
template <typename DerivedType, typename Type>
[[gnu::noinline]] bool IsDerivedFrom(const Type* obj) {
    const detail::RuntimeTypeInfo* typeInfo = DerivedType::GetRuntimeTypeInfoStatic();
    if (obj == nullptr)
        return false;

    for (const detail::RuntimeTypeInfo* current = obj->GetRuntimeTypeInfo(); current != nullptr;
         current = current->m_ParentTypeInfo) {
        if (current == typeInfo)
            return true;
    }

    return false;
}

}  // namespace nn::font
