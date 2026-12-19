#include "stdafx.h"
#include "DictKeyDAO.h"

bool DictKeyDAO::exists(int64_t dictKeyId)
{
	string sql = "SELECT COUNT(*) FROM t_dict_key"
		" WHERE dict_key_id = ? AND deleted_flag =0";//主键等于这个值，并且这一行没有被删除
	return sqlSession->executeQueryNumerical(sql, "%ll", dictKeyId) > 0;
	//运行提供的sql执行函数，第一个是sql语句，第二个是参数绑定，意思是把sql语句的？替换为"%ll", dictKeyId。
	//最后通过>0这个bool判断转化为01的布尔值
}