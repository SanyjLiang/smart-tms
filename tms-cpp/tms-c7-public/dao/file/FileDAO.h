#pragma once

#include "BaseDAO.h"
#include "domain/do/file/FileDO.h"

// t_file 的数据访问对象。
// 这里只负责文件元数据，不负责把文件内容写入磁盘。
// 当前阶段约定：只要请求通过登录鉴权，就允许按文件 ID 查询文件。
// 这里不增加 enterprise_id 或 owner_id 条件，文件权限由接口层统一控制。
class FileDAO : public BaseDAO
{
public:
    // 插入文件元数据，返回受影响行数。
    // zo_tms.t_file.file_id 不是 AUTO_INCREMENT，Service 必须在调用前生成并设置主键。
    int insertFile(const FileDO& data);

    // 按主键查询文件元数据。查不到时返回空指针。
    PtrFileDO selectFileById(int64_t fileId);

    // 按文件键查询文件元数据。查不到时返回空指针。
    PtrFileDO selectFileByKey(const std::string& fileKey);

    // 判断相对文件键是否已经存在。
    bool existsByFileKey(const std::string& fileKey);
};
