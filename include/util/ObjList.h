#ifndef UTIL_OBJLIST_H
#define UTIL_OBJLIST_H

#include "nw4r/ut/LinkList.h"
#include "util/ObjListNode.h"

namespace util {

template <typename T, typename Tag>
inline bool ObjListNode<T, Tag>::isLink() const {
    return mList != 0;
}

// TODO: the unchecked body is what scn/step/carryitem/User.cpp emits, where the assignment tests isLink before it
// calls unlink. It is opt-in until the units written with the checked one have been compared against it.
#ifdef UTIL_OBJLISTNODE_UNLINK_UNCHECKED
template <typename T, typename Tag>
inline void ObjListNode<T, Tag>::unlink() {
    static_cast<nw4r::ut::LinkList<ObjListNode, 0>*>(mList)->Erase(this);
    mList = 0;
}
#else
template <typename T, typename Tag>
inline void ObjListNode<T, Tag>::unlink() {
    if (isLink()) {
        static_cast<nw4r::ut::LinkList<ObjListNode, 0>*>(mList)->Erase(this);
        mList = 0;
    }
}
#endif

template <typename T, typename Tag>
ObjListNode<T, Tag>::~ObjListNode() {
    unlink();
}

}  // namespace util

#endif
