#pragma once
#ifndef _DICTKEYDO_H_
#define _DICTKEYDO_H_

#include <cstdint>
#include "../DoInclude.h"

/**
 * 字典类型表实体
 */

class DictKeyDO : public BaseDO
{
	// 字典类型id
	MYSQL_SYNTHESIZE(std::int64_t, dictKeyId, DictKeyId);
	// 编码
	MYSQL_SYNTHESIZE(std::string, keyCode, KeyCode);
	// 名称
	MYSQL_SYNTHESIZE(std::string, keyName, KeyName);
	// 备注
	MYSQL_SYNTHESIZE(std::string, remark, Remark);
	// 删除状态
	MYSQL_SYNTHESIZE(std::int32_t, deletedFlag, DeletedFlag);
	// 更新时间
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
	// 创建时间
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
	
public:
	DictKeyDO() : BaseDO("t_dict_key")
	{
		MYSQL_ADD_FIELD_PK("dict_key_id", "ll", dictKeyId);
		MYSQL_ADD_FIELD_NULLABLE("key_code", "s", keyCode, false);
		MYSQL_ADD_FIELD_NULLABLE("key_name", "s", keyName, false);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "i", deletedFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
	}
};

typedef std::shared_ptr<DictKeyDO> PtrDictKeyDO;
#endif // !_DICTKEYDO_H_