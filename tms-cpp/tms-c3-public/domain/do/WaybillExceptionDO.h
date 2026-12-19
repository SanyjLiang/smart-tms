#pragma once

#ifndef _WAYBILL_EXCEPTION_DO_H_
#define _WAYBILL_EXCEPTION_DO_H_
#include "DoInclude.h"
#include <cstdint>

/**

 */
class WaybillExceptionDO : public BaseDO
{
	// 异常ID
	MYSQL_SYNTHESIZE(uint64_t, exceptionId, ExceptionId);
	// 运单ID
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// 异常类型
	MYSQL_SYNTHESIZE(int32_t, exceptionType, ExceptionType);
	// 异常描述
	MYSQL_SYNTHESIZE(string, exceptionMessage, ExceptionMessage);
	// 删除状态
	MYSQL_SYNTHESIZE(bool, deletedFlag, DeletedFlag);
	// 创建人类型
	MYSQL_SYNTHESIZE(int32_t, createUserType, CreateUserType);
	// 创建人ID
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// 创建人名称
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// 创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// 更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	WaybillExceptionDO() : BaseDO("t_waybill_exception")
	{
		MYSQL_ADD_FIELD_PK("exception_id", "ull", exceptionId);
		MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ull", waybillId, false);
		MYSQL_ADD_FIELD_NULLABLE("exception_type", "i", exceptionType, false);
		MYSQL_ADD_FIELD_NULLABLE("exception_message", "s", exceptionMessage, true);
		MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "b", deletedFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_type", "i", createUserType, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ull", createUserId, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
	}
};

typedef std::shared_ptr<WaybillExceptionDO> PtrWaybillExceptionDO;

#endif // !_WAYBILL_EXCEPTION_DO_H_

