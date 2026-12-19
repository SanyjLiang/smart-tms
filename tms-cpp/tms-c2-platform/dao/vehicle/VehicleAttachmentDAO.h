#pragma once

#include "BaseDAO.h"

#include <cstdint>

// 车辆附件校验所需的只读数据访问对象。
// tms-c7-platform 和 tms-c7-public 是独立程序，不能直接依赖 public 模块的 FileDAO，
// 因此这里只提供查询 t_file.file_id 是否存在的最小能力。
class VehicleAttachmentDAO : public BaseDAO
{
public:
    // 判断 t_file 中是否存在指定文件。
    // 返回 true 表示数据库已确认文件存在；无法确认时返回 false。
    bool existsFile(int64_t fileId);
};
