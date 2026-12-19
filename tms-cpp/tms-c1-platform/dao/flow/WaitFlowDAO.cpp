#include "stdafx.h"
#include "WaitFlowDAO.h"
#include "WaitFlowMapper.h"

std::string WaitFlowDAO::queryConditionBuilder(const WaitFlowQuery::Wrapper& query, int64_t enterpriseId, int64_t employeeId, SqlParams& params)
{
	std::stringstream sql;
	// 只看审核中的
	sql << " WHERE i.audit_status IN (1, 2)";

	// 企业隔离，来自 token
	sql << " AND i.enterprise_id = ?";
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);

	// 待我审批：current_handlers 是逗号串
	sql << " AND FIND_IN_SET(?, i.current_handlers)";
	SQLPARAMS_PUSH(params, "ll", int64_t, employeeId);

	// 审核类型，0 表示不限
	if (query->flowType && query->flowType.getValue(0) > 0) {
		sql << " AND i.flow_type = ?";
		SQLPARAMS_PUSH(params, "i", int, query->flowType.getValue(0));
	}

	// 关键字：单号 / 提交人 / 第一个摘要字段
	if (query->searchWord && !query->searchWord->empty()) {
		sql << " AND (i.business_code LIKE ? OR e.actual_name LIKE ? OR i.extend_field1 LIKE ?)";
		std::string kw = "%" + query->searchWord.getValue("") + "%";
		SQLPARAMS_PUSH(params, "s", std::string, kw);
		SQLPARAMS_PUSH(params, "s", std::string, kw);
		SQLPARAMS_PUSH(params, "s", std::string, kw);
	}

	// 申请日期区间（含当天）
	if (query->submitStartDate && !query->submitStartDate->empty()) {
		sql << " AND DATE_FORMAT(i.create_time,'%Y-%m-%d') >= ?";
		SQLPARAMS_PUSH(params, "s", std::string, query->submitStartDate.getValue(""));
	}
	if (query->submitEndDate && !query->submitEndDate->empty()) {
		sql << " AND DATE_FORMAT(i.create_time,'%Y-%m-%d') <= ?";
		SQLPARAMS_PUSH(params, "s", std::string, query->submitEndDate.getValue(""));
	}

	// 创建日期，查当天
	if (query->createDate && !query->createDate->empty()) {
		sql << " AND DATE_FORMAT(i.create_time,'%Y-%m-%d') = ?";
		SQLPARAMS_PUSH(params, "s", std::string, query->createDate.getValue(""));
	}
	return sql.str();
}

uint64_t WaitFlowDAO::count(const WaitFlowQuery::Wrapper& query, int64_t enterpriseId, int64_t employeeId)
{
	SqlParams params;
	// 关键字要匹配提交人姓名，所以必须带上员工表
	std::string sql =
		"SELECT COUNT(*) FROM t_flow_instance i"
		" LEFT JOIN t_employee e ON e.employee_id = i.initiator_id";
	sql += queryConditionBuilder(query, enterpriseId, employeeId, params);
	return sqlSession->executeQueryNumerical(sql, params);
}

std::list<WaitFlowDO> WaitFlowDAO::selectWithPage(const WaitFlowQuery::Wrapper& query, int64_t enterpriseId, int64_t employeeId)
{
	SqlParams params;

	// 列顺序必须和 WaitFlowMapper 一致
	std::string sql =
		"SELECT i.instance_id, i.current_task_id, i.flow_type, i.audit_status,"
		" i.current_task_name, i.current_handler_names, i.create_time,"
		" i.extend_field1, i.extend_field_name1, i.extend_field2, i.extend_field_name2,"
		" i.extend_field3, i.extend_field_name3, i.extend_field4, i.extend_field_name4,"
		" i.extend_field5, i.extend_field_name5,"
		" e.actual_name"
		" FROM t_flow_instance i"
		" LEFT JOIN t_employee e ON e.employee_id = i.initiator_id";

	sql += queryConditionBuilder(query, enterpriseId, employeeId, params);
	sql += " ORDER BY i.create_time DESC, i.instance_id DESC";

	uint64_t pageIndex = query->pageIndex ? query->pageIndex.getValue(1) : 1;
	uint64_t pageSize  = query->pageSize  ? query->pageSize.getValue(10) : 10;
	if (pageIndex < 1)   pageIndex = 1;
	if (pageSize  < 1)   pageSize  = 10;
	if (pageSize  > 100) pageSize  = 100;
	sql += " LIMIT " + std::to_string((pageIndex - 1) * pageSize) + "," + std::to_string(pageSize);

	return sqlSession->executeQuery<WaitFlowDO>(sql, WaitFlowMapper(), params);
}

int WaitFlowDAO::finishInstanceTask(const std::string& instanceId, const std::string& currentTaskId, int64_t enterpriseId, int32_t auditStatus, const std::string& remark)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "i",  int,         auditStatus);
	SQLPARAMS_PUSH(params, "s",  std::string, remark);
	SQLPARAMS_PUSH(params, "s",  std::string, instanceId);
	SQLPARAMS_PUSH(params, "s",  std::string, currentTaskId);
	SQLPARAMS_PUSH(params, "ll", int64_t,     enterpriseId);

	// handle_flag = 0 保证只改还没被处理的那条
	std::string sql =
		"UPDATE t_flow_instance_task"
		" SET audit_status = ?, audit_remark = ?, handle_flag = 1, finish_time = NOW()"
		" WHERE instance_id = ? AND task_id = ? AND enterprise_id = ? AND handle_flag = 0";
	return sqlSession->executeUpdate(sql, params);
}

int WaitFlowDAO::updateInstanceStatus(const std::string& instanceId, int32_t auditStatus)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "i", int, auditStatus);
	SQLPARAMS_PUSH(params, "s", std::string, instanceId);

	std::string sql = "UPDATE t_flow_instance SET audit_status = ? WHERE instance_id = ?";
	return sqlSession->executeUpdate(sql, params);
}