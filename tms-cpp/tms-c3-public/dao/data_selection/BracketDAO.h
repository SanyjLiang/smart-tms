/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/28 14:10:00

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
#ifndef _BRACKET_DAO_
#define _BRACKET_DAO_
#include "BaseDAO.h"
#include "domain/do/BracketDO.h"
#include "domain/query/data_selection/BracketQuery.h"

// t_bracket 的查询 DAO，写入直接用 BaseDAO
class BracketDAO : public BaseDAO
{
private:
	// count 和 selectWithPage 共用的条件，参数也在这里塞进去
	std::string queryConditionBuilder(const BracketQuery::Wrapper& query, int64_t enterpriseId, SqlParams& params);
public:
	// 条件命中的总行数
	uint64_t count(const BracketQuery::Wrapper& query, int64_t enterpriseId);
	// 取一页数据
	std::list<BracketDO> selectWithPage(const BracketQuery::Wrapper& query, int64_t enterpriseId);
	// 按主键取单条
	PtrBracketDO selectById(int64_t bracketId);
};

#endif // !_BRACKET_DAO_
