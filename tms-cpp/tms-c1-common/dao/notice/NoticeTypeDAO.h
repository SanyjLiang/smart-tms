#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c8-xiaohai
 @Date: 2026/11/25

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at
      https://www.apache.org/licenses/LICENSE-2.0
*/
#include "BaseDAO.h"
#include <string>

class NoticeTypeDAO : public BaseDAO
{
public:
    // 按类型编号查类型名称，查不到返回空串
    std::string queryNameById(int64_t noticeTypeId);
};