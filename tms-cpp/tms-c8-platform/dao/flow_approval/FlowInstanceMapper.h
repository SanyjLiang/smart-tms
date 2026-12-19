#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/24 17:26:37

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
#ifndef C8_PLATFORM_FLOW_INSTANCE_MAPPER_H_
#define C8_PLATFORM_FLOW_INSTANCE_MAPPER_H_

#include "Mapper.h"
#include "domain/do/flow_approval/FlowInstanceDO.h"

class FlowInstanceMapper : public Mapper<PtrFlowInstanceDO>
{
public:
    PtrFlowInstanceDO mapper(ResultSet* resultSet) const override
    {
        auto row = std::make_shared<FlowInstanceDO>();
        row->setInstanceId(resultSet->getUInt64("instance_id"));
        row->setFlowType(resultSet->getInt("flow_type"));
        row->setAuditStatus(resultSet->getInt("audit_status"));

        row->setCurrentTaskId(resultSet->getUInt64("current_task_id"));
        row->setCurrentTaskName(resultSet->getString("current_task_name"));
        row->setCurrentHandlerNames(resultSet->getString("current_handler_names"));

        row->setBusinessCode(readText(resultSet, "business_code"));
        row->setCreateTime(resultSet->getString("create_time"));

        row->setExtendField1(readText(resultSet, "extend_field1"));
        row->setExtendFieldName1(readText(resultSet, "extend_field_name1"));
        row->setExtendField2(readText(resultSet, "extend_field2"));
        row->setExtendFieldName2(readText(resultSet, "extend_field_name2"));
        row->setExtendField3(readText(resultSet, "extend_field3"));
        row->setExtendFieldName3(readText(resultSet, "extend_field_name3"));
        row->setExtendField4(readText(resultSet, "extend_field4"));
        row->setExtendFieldName4(readText(resultSet, "extend_field_name4"));
        row->setExtendField5(readText(resultSet, "extend_field5"));
        row->setExtendFieldName5(readText(resultSet, "extend_field_name5"));
        row->setExtendField6(readText(resultSet, "extend_field6"));
        row->setExtendFieldName6(readText(resultSet, "extend_field_name6"));
        row->setExtendField7(readText(resultSet, "extend_field7"));
        row->setExtendFieldName7(readText(resultSet, "extend_field_name7"));
        row->setExtendField8(readText(resultSet, "extend_field8"));
        row->setExtendFieldName8(readText(resultSet, "extend_field_name8"));
        row->setExtendField9(readText(resultSet, "extend_field9"));
        row->setExtendFieldName9(readText(resultSet, "extend_field_name9"));
        row->setExtendField10(readText(resultSet, "extend_field10"));
        row->setExtendFieldName10(readText(resultSet, "extend_field_name10"));

        return row;
    }

private:
    static std::string readText(ResultSet* resultSet, const char* column)
    {
        if (resultSet->isNull(column))
        {
            return {};
        }
        return resultSet->getString(column);
    }
};

#endif // C8_PLATFORM_FLOW_INSTANCE_MAPPER_H_
