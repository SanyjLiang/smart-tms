#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/23 14:51:35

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
#include "Mapper.h"
#include "domain/do/pb/EmployeeDO.h"
#include "domain/do/pb/FileDO.h"

class EmployeeNameMapper : public Mapper<PtrEmployeeDO> {
public:
    PtrEmployeeDO mapper(sql::ResultSet* rows) const override {
        auto employee = std::make_shared<EmployeeDO>();
        employee->setEmployeeId(rows->getInt64("employee_id"));
        employee->setActualName(rows->getString("actual_name").asStdString());
        return employee;
    }
};

class FileAccessMapper : public Mapper<PtrFileDO> {
public:
    PtrFileDO mapper(sql::ResultSet* rows) const override {
        auto file = std::make_shared<FileDO>();
        file->setFileKey(rows->getString("file_key").asStdString());
        if (!rows->isNull("file_name")) file->setFileName(rows->getString("file_name").asStdString());
        return file;
    }
};
