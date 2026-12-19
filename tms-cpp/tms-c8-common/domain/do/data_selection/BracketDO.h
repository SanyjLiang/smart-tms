#pragma once

/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/23 19:39:20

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
#ifndef C8_COMMON_BRACKET_DO_H_
#define C8_COMMON_BRACKET_DO_H_

#include "../DoInclude.h"

class BracketDO : public BaseDO
{
    MYSQL_SYNTHESIZE(uint64_t, bracketId, BracketId);
    MYSQL_SYNTHESIZE(std::string, bracketNo, BracketNo);
    MYSQL_SYNTHESIZE(std::string, bracketType, BracketType);
public:
    BracketDO() : BaseDO("t_bracket")
    {
		MYSQL_ADD_FIELD_PK("bracket_id", "ull", bracketId);
		MYSQL_ADD_FIELD("bracket_no", "s", bracketNo);
		MYSQL_ADD_FIELD("type", "s", bracketType);
    }
};

typedef std::shared_ptr<BracketDO> PtrBracketDO;

#endif // C8_COMMON_BRACKET_DO_H_
