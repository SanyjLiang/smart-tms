#ifndef _FILE_DO_H_
#define _FILE_DO_H_
#include "../DoInclude.h"

class FileDO : public BaseDO
{
	// 主键ID bigint（框架按 string 绑定）
	MYSQL_SYNTHESIZE(string, fileId, FileId);
	// 文件夹类型
	MYSQL_SYNTHESIZE(int, folderType, FolderType);
	// 文件名称
	MYSQL_SYNTHESIZE(string, fileName, FileName);
	// 文件大小
	MYSQL_SYNTHESIZE(int, fileSize, FileSize);
	// 文件key
	MYSQL_SYNTHESIZE(string, fileKey, FileKey);
	// 文件类型
	MYSQL_SYNTHESIZE(string, fileType, FileType);
	// 创建人ID bigint（框架按 string 绑定）
	MYSQL_SYNTHESIZE(string, creatorId, CreatorId);
	// 创建人姓名
	MYSQL_SYNTHESIZE(string, creatorName, CreatorName);
	// 上次更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// 创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	FileDO() : BaseDO("t_file")
	{
		MYSQL_ADD_FIELD_PK("file_id", "s", fileId);
		MYSQL_ADD_FIELD("folder_type", "i", folderType);
		MYSQL_ADD_FIELD_NULLABLE("file_name", "s", fileName, false);
		MYSQL_ADD_FIELD_NULLABLE("file_size", "i", fileSize, false);
		MYSQL_ADD_FIELD("file_key", "s", fileKey);
		MYSQL_ADD_FIELD("file_type", "s", fileType);
		MYSQL_ADD_FIELD_NULLABLE("creator_id", "s", creatorId, false);
		MYSQL_ADD_FIELD_NULLABLE("creator_name", "s", creatorName, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "s", updateTime, false);
		MYSQL_ADD_FIELD("create_time", "s", createTime);
	}
};

typedef std::shared_ptr<FileDO> PtrFileDO;

class FileViewDO : public FileDO {
	MYSQL_SYNTHESIZE(string, downloadUrl, DownloadUrl);
};
typedef std::shared_ptr<FileViewDO> PtrFileViewDO;

/**
 * Minimal row object for the download flow.
 *
 * The FileDO above is the shared row object used by the Celine and DuckGraham
 * file modules and keeps camelCase members. The download module reads only a
 * handful of columns with snake_case members, so it keeps its own row object
 * here instead of changing the shared contract. Both map the same table t_file.
 */
class FileDownloadDO : public BaseDO
{
	MYSQL_SYNTHESIZE(string, file_id, File_id);
	MYSQL_SYNTHESIZE(int, folder_type, Folder_type);
	MYSQL_SYNTHESIZE(string, file_name, File_name);
	MYSQL_SYNTHESIZE(int, file_size, File_size);
	MYSQL_SYNTHESIZE(string, file_key, File_key);
	MYSQL_SYNTHESIZE(string, file_type, File_type);
	MYSQL_SYNTHESIZE(string, creator_id, Creator_id);
	MYSQL_SYNTHESIZE(string, creator_name, Creator_name);
	MYSQL_SYNTHESIZE(string, update_time, Update_time);
	MYSQL_SYNTHESIZE(string, create_time, Create_time);
public:
	FileDownloadDO() : BaseDO("t_file")
	{
		MYSQL_ADD_FIELD_PK("file_id", "s", file_id);
		MYSQL_ADD_FIELD("folder_type", "i", folder_type);
		MYSQL_ADD_FIELD("file_name", "s", file_name);
		MYSQL_ADD_FIELD("file_size", "i", file_size);
		MYSQL_ADD_FIELD("file_key", "s", file_key);
		MYSQL_ADD_FIELD("file_type", "s", file_type);
		MYSQL_ADD_FIELD("creator_id", "s", creator_id);
		MYSQL_ADD_FIELD("creator_name", "s", creator_name);
		MYSQL_ADD_FIELD("update_time", "s", update_time);
		MYSQL_ADD_FIELD("create_time", "s", create_time);
	}
};

typedef std::shared_ptr<FileDownloadDO> PtrFileDownloadDO;
#endif // !_FILE_DO_H_