#include "Global.h"

// 26.60: bedrock_runtime_api.lib 已经导出 ItemInstance::ItemInstance()（26.51 时代缺失，
// 本地补过，现在再定义会 LNK2005），所以这里不再定义 ItemInstance。
//
// 但仍有两个构造函数在 26.60 的导入库里找不到：
//   - Bedrock::StaticOptimizedString::StaticOptimizedString()  (SemVersion 构造函数引用)
//   - ItemDescriptorCount::ItemDescriptorCount()               (Recipes::Type 的 std::vector 引用)
// 两者都不含额外成员状态，可以在本地补齐。ItemDescriptor 的拷贝构造函数不能碰 ——
// 它在头里是隐式声明且因 std::unique_ptr 成员被删除。

Bedrock::StaticOptimizedString::StaticOptimizedString() : mData{} {}

ItemDescriptorCount::ItemDescriptorCount() : mStackSize(0) {}
