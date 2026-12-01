#include "Global.h"

// 26.60: bedrock_runtime_api.lib 现在自带这些构造函数的定义（26.51 时代缺失，
// 所以才在本地补 ItemInstance / ItemDescriptorCount / StaticOptimizedString 的
// 构造函数）。本地再定义一次会触发 LNK2005 "already defined"。
//
// 若后续某个版本又开始缺符号，链接器会报 unresolved external，届时在这里按需补回，
// 但不要重复定义 ItemDescriptor 的拷贝构造函数 —— 它在头里是隐式声明且被删除的。
