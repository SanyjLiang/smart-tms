#pragma once

#ifndef _TRAILERSERVICE_H_
#define _TRAILERSERVICE_H_

#include <list>
#include "domain/query/Celine/trailer/TrailerQuery.h"
#include "domain/dto/Celine/trailer/TrailerDTO.h"
using namespace oatpp;

/**
 * 挂车业务层：获取挂车名称列表
 */
class TrailerService
{
public:
	// 按状态查询挂车名称列表（DO -> DTO 转换在循环内完成）
	std::list<TrailerDTO::Wrapper> queryNameList(const TrailerQuery::Wrapper& query);
};

#endif // !_TRAILERSERVICE_H_
