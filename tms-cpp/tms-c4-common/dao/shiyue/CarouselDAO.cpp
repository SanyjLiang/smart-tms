#include "stdafx.h"
#include "CarouselDAO.h"
#include "PicMapper.h"

std::list<PtrPicDO> CarouselDAO::selectEnabledByType(int type)
{
    const std::string sql =
        "SELECT pic_id, type, enterprise_id, title, remark, img_key, "
        "enable_flag, seq, start_time, end_time, update_time, create_time, "
        "create_user_id, create_user_name "
        "FROM t_pic "
        "WHERE enable_flag = 1 AND type = ? "
        "AND start_time <= NOW() AND end_time >= NOW() "
        "ORDER BY seq ASC, pic_id DESC";

    return sqlSession->executeQuery<PtrPicDO>(sql, PicMapper(), "%i", type);
}
