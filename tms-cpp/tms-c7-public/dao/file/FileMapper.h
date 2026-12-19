#pragma once

#include "Mapper.h"
#include "domain/do/file/FileDO.h"

// 文件表结果映射器。
// 数据库查询出来的是一行普通数据，这个类负责把每一列放进 FileDO。
class FileMapper : public Mapper<PtrFileDO>
{
public:
    // ResultSet 指向数据库查询结果的当前行。
    // 返回的 FileDO 会被 DAO 交给 Service 继续使用。
    PtrFileDO mapper(ResultSet* resultSet) const override;
};
