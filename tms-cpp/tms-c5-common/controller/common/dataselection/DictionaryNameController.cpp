/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yi
 @Date: 2026/11/28

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/#include "stdafx.h"
#include "DictionaryNameController.h"
#include "service/common/dataselection/DictionaryNameService.h"

DictionaryNameListJsonVO::Wrapper DictionaryNameController::execQueryDictionaryNames(const DictNameQuery::Wrapper& query)
{
    auto result = DictionaryNameListJsonVO::createShared();
    if (!query)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        return result;
    }
    const auto error = query->validate();
    if (!error.empty())
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = error;
        return result;
    }
    result->success(DictionaryNameService().queryByCondition(query));
    return result;
}

DictionaryNameListJsonVO::Wrapper DictionaryNameController::responseExample()
{
    auto result = DictionaryNameListJsonVO::createShared();
    auto item = DictionaryNameVO::createShared();
    item->dictValueId = 1;
    item->valueCode = "11";
    item->valueName = "Box truck";
    item->sort = 1;
    auto data = oatpp::List<DictionaryNameVO::Wrapper>::createShared();
    data->push_back(item);
    result->success(data);
    return result;
}