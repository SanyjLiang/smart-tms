#include "stdafx.h"
#include "FileMapper.h"

PtrFileDO FileMapper::mapper(ResultSet* resultSet) const
{
    // 每次调用都要创建一个新对象，不要把上一行的数据复用进来。
    auto data = std::make_shared<FileDO>();

    // t_file.file_id 是 bigint，对应 C++ 的 int64_t。
    data->setFileId(resultSet->getInt64("file_id"));

    // folder_type 是 tinyint unsigned，对应 uint32_t。
    data->setFolderType(resultSet->getUInt("folder_type"));

    // 文件显示名允许为空。
    // 数据库中的 NULL 映射为空字符串，避免业务层拿到无意义的驱动默认值。
    data->setFileName(
        resultSet->isNull("file_name")
            ? ""
            : resultSet->getString("file_name").c_str());

    // file_size 在数据库中是 int，单位是字节。
    // 当前上传上限为 20 MB，不会超过 int 的范围。
    data->setFileSize(
        resultSet->isNull("file_size")
            ? 0
            : resultSet->getInt("file_size"));

    // file_key 是相对存储路径，也是文件下载时定位物理文件的依据。
    data->setFileKey(resultSet->getString("file_key").c_str());

    // file_type 保存数据库字段可容纳的短类型码，例如 PDF、DOCX、XLSX。
    // 下载时由 Service 根据短类型码恢复为标准 MIME。
    data->setFileType(
        resultSet->isNull("file_type")
            ? ""
            : resultSet->getString("file_type").c_str());

    // creator_id 是 bigint，允许为空。
    data->setCreatorId(
        resultSet->isNull("creator_id")
            ? 0
            : resultSet->getInt64("creator_id"));
    data->setCreatorName(
        resultSet->isNull("creator_name")
            ? ""
            : resultSet->getString("creator_name").c_str());

    // 这里仍然用字符串承载 datetime。
    // 项目已有 Mapper 都采用这种方式，可以避免引入额外的日期类型转换。
    data->setUpdateTime(
        resultSet->isNull("update_time")
            ? ""
            : resultSet->getString("update_time").c_str());
    data->setCreateTime(
        resultSet->isNull("create_time")
            ? ""
            : resultSet->getString("create_time").c_str());

    return data;
}
