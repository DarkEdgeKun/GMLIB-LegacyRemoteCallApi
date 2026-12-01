#include "Global.h"

// BDS 26.51 no longer exports these symbols from the server binary; the headers still declare them
// (26.51 declares ItemInstance's default constructor for the client only), so the definitions live
// here instead of coming out of the archives. ItemInstance and RecipeIngredient add no members of
// their own, which makes the constructors below complete.

ItemInstance::ItemInstance() : ItemStackBase() {}

// 26.60: ItemDescriptor 的拷贝构造函数在头文件里是隐式声明的（且因 std::unique_ptr 成员被删除），
// 这里不能再给出定义 —— clang 会报 "definition of implicitly declared copy constructor"。
// 需要拷贝语义的地方一律走 operator=(ItemDescriptor const&)，它仍然有 MCAPI 导出。

ItemDescriptorCount::ItemDescriptorCount() : mStackSize(0) {}

namespace Bedrock {
StaticOptimizedString::StaticOptimizedString() : mData{} {}
} // namespace Bedrock
