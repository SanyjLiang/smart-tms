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
#include "DictionaryNameService.h"
#include "dao/common/dataselection/DictValueDAO.h"

oatpp::List<DictionaryNameVO::Wrapper> DictionaryNameService::queryByCondition(const DictNameQuery::Wrapper& query)
{
    auto result = oatpp::List<DictionaryNameVO::Wrapper>::createShared();
    if (!query)
        return result;
    const std::string keyCode = query->dictKeyCode ? query->dictKeyCode.getValue({}) : std::string();
    const std::string keyword = query->keyword ? query->keyword.getValue({}) : std::string();
    DictValueDAO dao;
    const auto rows = keyCode.empty() ? dao.queryAllValues(keyword) : dao.queryByKeyCode(keyCode, keyword);
    for (auto& item : rows)
    {
        auto vo = DictionaryNameVO::createShared();
        vo->dictValueId = item->getDictValueId();
        vo->valueCode = item->getValueCode();
        vo->valueName = item->getValueName();
        vo->sort = item->getSort();
        result->push_back(vo);
    }
    return result;
}