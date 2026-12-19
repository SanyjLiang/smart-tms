#include "stdafx.h"
#include "TrailerDAO.h"
#include "TrailerMapper.h"

std::list<PtrBracketDO> TrailerDAO::selectNameList(const int& status)
{
	// 显式列字段，禁止 select *；按主键排序保证列表顺序稳定
	string sql = "SELECT bracket_id, bracket_no, audit_status FROM t_bracket WHERE audit_status = ? AND deleted_flag = 0 ORDER BY bracket_id";
	// executeQuery
	return sqlSession->executeQuery<PtrBracketDO>(sql, TrailerMapper(), "%i", status);
}
