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

#include "BracketDAO.h"

class BracketMapper final : public Mapper<std::shared_ptr<BracketDO>>
{
public:
    std::shared_ptr<BracketDO> mapper(sql::ResultSet* result) const override
    {
        auto data = std::make_shared<BracketDO>();
        data->setBracketId(result->getInt64("item_id"));
        data->setBracketNo(result->getString("bracket_no").asStdString());
        data->setType(result->getString("type").asStdString());
        data->setOwner(result->getString("owner").asStdString());
        data->setAuditStatus(result->getInt("audit_status"));
        return data;
    }
};
