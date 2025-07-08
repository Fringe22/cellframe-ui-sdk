#include "../generic/DapGenericModel.h"
#include "../generic/DapGenericModelImpl.h"
#include "HistoryItemStruct.h"

// Explicit template instantiations for specific types
// This file should be included in projects that want to use these specific instantiations

template class DapGenericModel<HistoryItem>;
template class DapGenericBridge<HistoryItem>; 