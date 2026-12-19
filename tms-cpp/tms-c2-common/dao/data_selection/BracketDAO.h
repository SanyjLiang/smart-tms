#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/23 21:30:00

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#ifndef C8_COMMON_BRACKET_DAO_H_
#define C8_COMMON_BRACKET_DAO_H_

#include <cstdint>
#include <list>
#include <string>

#include "BaseDAO.h"
#include "domain/do/data_selection/BracketDO.h"
#include "domain/query/data_selection/TrailerNameQuery.h"

class BracketDAO : public BaseDAO
{
private:
    std::string queryConditionBuilder(
        const TrailerNameQuery::Wrapper& query,
        int64_t enterpriseId,
        SqlParams& params);

public:
    uint64_t count(
        const TrailerNameQuery::Wrapper& query,
        int64_t enterpriseId);

    std::list<PtrBracketDO> selectWithPage(
        const TrailerNameQuery::Wrapper& query,
        int64_t enterpriseId);
};

#endif // C8_COMMON_BRACKET_DAO_H_
