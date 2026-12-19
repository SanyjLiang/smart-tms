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
*/#ifndef _DICTIONARY_NAME_SERVICE_H_
#define _DICTIONARY_NAME_SERVICE_H_

#include "domain/GlobalInclude.h"
#include "domain/query/common/dataselection/DictNameQuery.h"
#include "domain/vo/common/dataselection/DictionaryNameVO.h"

class DictionaryNameService
{
public:
    // Query the dictionary values selected by the query object
    oatpp::List<DictionaryNameVO::Wrapper> queryByCondition(const DictNameQuery::Wrapper& query);
};

#endif // !_DICTIONARY_NAME_SERVICE_H_