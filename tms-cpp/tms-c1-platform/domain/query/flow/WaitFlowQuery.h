#pragma once
#ifndef _WAITEFLOW_QUERY_H_
#define _WAITEFLOW_QUERY_H_
#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 待审批列表查询（C8 契约）
 * employeeId / enterpriseId 不在这里，从 token 取
 */
class WaitFlowQuery : public PageQuery
{
	DTO_INIT(WaitFlowQuery, PageQuery);

	// 关键字，默认不限
	API_DTO_FIELD_DEFAULT(String, searchWord, ZH_WORDS_GETTER("flow-approval.field.searchWord"));
	// 审核类型：0不限 1运单调度 2油卡充值 3付款 4收款
	API_DTO_FIELD_DEFAULT(Int32, flowType, ZH_WORDS_GETTER("flow-approval.field.flowType"));
	// 申请开始日期 yyyy-MM-dd
	API_DTO_FIELD_DEFAULT(String, submitStartDate, ZH_WORDS_GETTER("flow-approval.field.submitStartDate"));
	// 申请结束日期 yyyy-MM-dd
	API_DTO_FIELD_DEFAULT(String, submitEndDate, ZH_WORDS_GETTER("flow-approval.field.submitEndDate"));
	// 创建日期 yyyy-MM-dd，查当天
	API_DTO_FIELD_DEFAULT(String, createDate, ZH_WORDS_GETTER("flow-approval.field.createDate"));

public:
	std::string validate()
	{
		// 先判空再取值，空包装器直接比大小会崩
		if (flowType)
		{
			int ft = flowType.getValue(0);
			if (ft < 0 || ft > 4) return "flowType must be 0~4";
		}
		if (pageIndex && pageIndex.getValue(1) < 1) return "pageIndex starts from 1";
		if (pageSize)
		{
			uint64_t ps = pageSize.getValue(10);
			if (ps < 1 || ps > 100) return "pageSize must be 1~100";
		}
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif