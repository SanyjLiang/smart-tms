#include "stdafx.h"
#include "TrailerController.h"
#include "service/Celine/trailer/TrailerService.h"

TrailerListJsonVO::Wrapper TrailerController::execQueryNameList(const TrailerQuery::Wrapper& query)
{
	auto vo = TrailerListJsonVO::createShared();
	TrailerService ts;
	// service 查出挂车列表，逐条装进列表响应壳
	for (auto& dto : ts.queryNameList(query)) { vo->addData(dto); }
	vo->success(vo->data);
	return vo;
}
