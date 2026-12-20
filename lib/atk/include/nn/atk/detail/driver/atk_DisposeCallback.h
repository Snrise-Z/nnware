/**
 * @file atk_DisposeCallback.h
 * @brief Base class of the objects the sound driver notifies when sound data is disposed of.
 */

#pragma once

namespace nn::atk::detail::driver {

class DisposeCallbackManager;

/// Base class of the sound objects that keep addresses into the sound data memory. The sound driver
/// keeps a list of them so that it can call InvalidateData() when the memory the sound data was
/// loaded into is disposed of.
class DisposeCallback {
public:
    DisposeCallback();
    virtual ~DisposeCallback();

    /// Drops every address the object cached for the given range of disposed sound data.
    virtual void InvalidateData(const void* start, const void* end) = 0;

private:
    friend class DisposeCallbackManager;

    /// Node of the list DisposeCallbackManager keeps the registered callbacks in. A callback that
    /// is not registered points to itself.
    struct Node {
        Node* mPrev;  // 0x00
        Node* mNext;  // 0x08
    };
    Node mNode;  // 0x08
};

inline DisposeCallback::DisposeCallback() : mNode{&mNode, &mNode} {}

static_assert(sizeof(DisposeCallback) == 0x18,
              "nn::atk::detail::driver::DisposeCallback size mismatch");

}  // namespace nn::atk::detail::driver
