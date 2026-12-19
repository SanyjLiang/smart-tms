#pragma once
#ifndef _FILEDO_H_
#define _FILEDO_H_
#include "DoInclude.h"
#include <cstdint>

// 文件信息存储数据模型
class FileDO : public BaseDO {

	// 文件唯一标识
	MYSQL_SYNTHESIZE(uint64_t, fileId, FileId);
	// 文件夹类型
	MYSQL_SYNTHESIZE(int, folderType, FolderType);
	// 文件名
	MYSQL_SYNTHESIZE(std::string, fileName, FileName);
	// 文件大小
	MYSQL_SYNTHESIZE(int32_t, fileSize, FileSize);
	// 文件Key
	MYSQL_SYNTHESIZE(std::string, fileKey, FileKey);
	// 文件类型
	MYSQL_SYNTHESIZE(std::string, fileType, FileType);
	// 创建者ID
	MYSQL_SYNTHESIZE(uint64_t, creatorId, CreatorId);
	// 创建者名称
	MYSQL_SYNTHESIZE(std::string, creatorName, CreatorName);
	// 上次更新时间
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
	// 创建时间
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
	FileDO() :BaseDO("t_file") {

		MYSQL_ADD_FIELD_PK("file_id", "ull", fileId);
		MYSQL_ADD_FIELD_NULLABLE("folder_type", "i", folderType, false);
		MYSQL_ADD_FIELD_NULLABLE("file_name", "s", fileName, true);
		MYSQL_ADD_FIELD_NULLABLE("file_size", "i", fileSize, true);
		MYSQL_ADD_FIELD_NULLABLE("file_key", "s", fileKey, false);
		MYSQL_ADD_FIELD_NULLABLE("file_type", "s", fileType, false);
		MYSQL_ADD_FIELD_NULLABLE("creator_id", "ull", creatorId, true);
		MYSQL_ADD_FIELD_NULLABLE("creator_name", "s", creatorName, true);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
	}
};

// 智能指针别名
typedef std::shared_ptr<FileDO> PtrFileDO;

#endif // !_FILEDO_H_