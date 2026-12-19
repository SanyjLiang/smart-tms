#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zero-one
 @Date: 2025/11/20 11:20:00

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
#include "BaseDAO.h"
#include <string>

class EnterpriseIdMapper : public Mapper<std::string> {
public:
    std::string mapper(ResultSet* resultSet) const override {
        return std::to_string(resultSet->getInt64(1));
    }
};

class EmployeeDAO : public BaseDAO {
public:
    std::string queryEnterpriseId(const std::string& employeeId);
};
