#pragma once
#ifndef _WAIT_FLOW_MAPPER_
#define _WAIT_FLOW_MAPPER_
#include "Mapper.h"
#include "domain/do/flow/WaitFlowDO.h"

// 列顺序必须和 WaitFlowDAO::selectWithPage 的 SELECT 一致
//  1 instance_id            10 extend_field_name2
//  2 current_task_id        11 extend_field3
//  3 flow_type              12 extend_field_name3
//  4 audit_status           13 extend_field4
//  5 current_task_name      14 extend_field_name4
//  6 current_handler_names  15 extend_field5
//  7 create_time            16 extend_field_name5
//  8 extend_field1          18 actual_name
//  9 extend_field_name1
class WaitFlowMapper : public Mapper<WaitFlowDO> {
private:
	static std::string str(ResultSet* rs, int index) {
		return rs->isNull(index) ? std::string() : std::string(rs->getString(index));
	}
public:
	WaitFlowDO mapper(ResultSet* rs) const override {
		WaitFlowDO data;
		// 主键和主要信息
		data.setInstanceId(std::to_string(rs->getInt64(1)));
		data.setCurrentTaskId(std::to_string(rs->isNull(2) ? 0 : rs->getInt64(2)));
		data.setFlowType(rs->getInt(3));
		data.setAuditStatus(rs->getInt(4));
		data.setCurrentTaskName(str(rs, 5));
		data.setCurrentHandlerNames(str(rs, 6));
		data.setCreateTime(str(rs, 7));
		// 5 组扩展字段，可能为空
		data.setExtendField1(str(rs, 8));
		data.setExtendFieldName1(str(rs, 9));
		data.setExtendField2(str(rs, 10));
		data.setExtendFieldName2(str(rs, 11));
		data.setExtendField3(str(rs, 12));
		data.setExtendFieldName3(str(rs, 13));
		data.setExtendField4(str(rs, 14));
		data.setExtendFieldName4(str(rs, 15));
		data.setExtendField5(str(rs, 16));
		data.setExtendFieldName5(str(rs, 17));
		// 联表字段：提交人姓名
		data.setInitiatorName(str(rs, 18));
		return data;
	}
};
#endif