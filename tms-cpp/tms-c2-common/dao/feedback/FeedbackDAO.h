#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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
#ifndef _FEEDBACK_DAO_H_
#define _FEEDBACK_DAO_H_

#include "BaseDAO.h"
#include "domain/do/feedback/FeedbackDO.h"
#include "domain/query/feedback_query.hpp"

class FeedbackDAO : public BaseDAO
{
private:
    std::string buildQueryCondition(const FeedbackQuery::Wrapper& query, SqlParams& params) const;

public:
    uint64_t count(const FeedbackQuery::Wrapper& query);
    std::list<PtrFeedbackDO> selectWithPage(const FeedbackQuery::Wrapper& query);
    PtrFeedbackDO selectById(uint64_t feedbackId);
    uint64_t selectDepartmentIdByUserId(uint64_t userId);
};

#endif // !_FEEDBACK_DAO_H_
