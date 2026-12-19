#pragma once

#ifndef _TRAILERDAO_H_
#define _TRAILERDAO_H_

#include <list>
#include "BaseDAO.h"
// t_bracket 的 DO 由 wan 书写（domain/do/wan/BracketDO.h），全组共用，直接引用
#include "domain/do/wan/BracketDO.h"

/**
 * 挂车数据操作类（t_bracket 托架表）
 */
class TrailerDAO : public BaseDAO
{
public:
	// 按审核状态查询挂车名称列表（查多个用 select 前缀）
	std::list<PtrBracketDO> selectNameList(const int& status);
};

#endif // !_TRAILERDAO_H_