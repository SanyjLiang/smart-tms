/* Copyright Zero One Star. All rights reserved.
 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy at http://www.apache.org/licenses/LICENSE-2.0
 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License. */
#pragma once
#include "Mapper.h"
#include "domain/do/bieli/FeedbackDO.h"
class FeedbackEmployeeMapper : public Mapper<FeedbackDO>
{
public:
    FeedbackDO mapper(ResultSet* resultSet) const override
    {
        FeedbackDO data;
        data.setCreateUserId(resultSet->getInt64(1));
        data.setDepartmentId(resultSet->getInt64(2));
        data.setCreateUserName(resultSet->getString(3));
        return data;
    }
};
