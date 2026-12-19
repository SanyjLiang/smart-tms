#pragma once

#include "Mapper.h"
#include "domain/do/pic/PicDO.h"

// t_pic 表结果映射器。
// PicDO 已存在，Mapper 负责把查询结果的 14 个字段放入 DO。
class PicMapper : public Mapper<PtrPicDO>
{
public:
    PtrPicDO mapper(ResultSet* resultSet) const override;
};
