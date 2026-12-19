#pragma once
#ifndef _WAIT_FLOW_DAO_
#define _WAIT_FLOW_DAO_
#include "BaseDAO.h"
#include "domain/do/flow/WaitFlowDO.h"
#include "domain/query/flow/WaitFlowQuery.h"

class WaitFlowDAO : public BaseDAO
{
private:
	// 条件拼装：企业和员工来自 token，不能由前端传
	std::string queryConditionBuilder(const WaitFlowQuery::Wrapper& query, int64_t enterpriseId, int64_t employeeId, SqlParams& params);
public:
	// 总条数
	uint64_t count(const WaitFlowQuery::Wrapper& query, int64_t enterpriseId, int64_t employeeId);
	// 当前页数据
	std::list<WaitFlowDO> selectWithPage(const WaitFlowQuery::Wrapper& query, int64_t enterpriseId, int64_t employeeId);
	// 审核：更新t_flow_instance_task，返回影响行数
	int finishInstanceTask(const std::string& instanceId, const std::string& currentTaskId, int64_t enterpriseId, int32_t auditStatus, const std::string& remark);
	// 审核：更新t_flow_instance
	int updateInstanceStatus(const std::string& instanceId, int32_t auditStatus);
};
#endif