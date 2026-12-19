
#include "stdafx.h"
#include "TrailerService.h"
#include "dao/Celine/trailer/TrailerDAO.h"

std::list<TrailerDTO::Wrapper> TrailerService::queryNameList(const TrailerQuery::Wrapper& query)
{
	std::list<TrailerDTO::Wrapper> result;
	// 审核状态：前端传了用前端的，没传默认 2（审核通过才可选车；1待审核 2审核通过 3驳回）
	int status = query->status.getValue(2);

	// 查库（DAO 内部已过滤 deleted_flag = 0）
	TrailerDAO dao;
	auto list = dao.selectNameList(status);

	// DO -> DTO 逐条转换
	for (auto& tdo : list) {
		auto dto = TrailerDTO::createShared();
        dto->id = std::to_string(tdo->getBracketId()); 
		dto->trailerName = tdo->getBracketNo();

		// t_bracket 无单独车牌列，车牌暂托架号兼任（有独立列后改这里）
		dto->plateNo = tdo->getBracketNo();
		dto->status = tdo->getAuditStatus();
		result.push_back(dto);
	}
	return result;
}
