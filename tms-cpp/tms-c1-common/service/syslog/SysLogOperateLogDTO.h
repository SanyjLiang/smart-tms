#ifndef _SYS_LOG_OPERATE_LOG_DTO_H_
#define _SYS_LOG_OPERATE_LOG_DTO_H_

#include "oatpp/core/data/mapping/type/Object.hpp"
#include "oatpp/core/macro/codegen.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Request body of POST /syslog/operate-log/add (owned by the Java team).
 *
 * Field names and order follow the Java DTO. All fields are optional on the
 * Java side, but we fill as many as possible.
 */
class SysLogOperateLogDTO : public oatpp::DTO
{
	DTO_INIT(SysLogOperateLogDTO, DTO);

	DTO_FIELD(Int64, operateUserId);
	DTO_FIELD(String, operateUserName);
	DTO_FIELD(Int64, enterpriseId);
	DTO_FIELD(String, module);
	DTO_FIELD(String, content);
	DTO_FIELD(String, url);
	DTO_FIELD(String, method);
	DTO_FIELD(String, param);
	DTO_FIELD(Int32, successFlag);
	DTO_FIELD(String, failReason);
	DTO_FIELD(String, ip);
	DTO_FIELD(String, userAgent);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_SYS_LOG_OPERATE_LOG_DTO_H_
