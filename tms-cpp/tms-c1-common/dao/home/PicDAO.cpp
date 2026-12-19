/*
 Copyright Zero One Star. All rights reserved.

 @Author: c8-xiaohai
 @Date: 2026/11/25

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at
      https://www.apache.org/licenses/LICENSE-2.0
*/
#include "stdafx.h"
#include "PicDAO.h"
#include "PicMapper.h"

std::list<PicDO> PicDAO::selectEnabled(int64_t enterpriseId, int type)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "i", int, type);
    SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);

    string sql = "SELECT pic_id,type,enterprise_id,title,remark,img_key,enable_flag,seq,"
                 "start_time,end_time,update_time,create_time,create_user_id,create_user_name "
                 "FROM t_pic "
                 "WHERE enable_flag = 1 AND type = ? AND enterprise_id = ? "
                 "AND start_time <= NOW() AND end_time >= NOW() "
                 "ORDER BY seq ASC, pic_id ASC LIMIT 20";
    return sqlSession->executeQuery<PicDO>(sql, PicMapper(), params);
}