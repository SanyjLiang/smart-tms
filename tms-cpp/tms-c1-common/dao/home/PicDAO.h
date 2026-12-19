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
#include "../../domain/do/file/PicDO.h"
#include <list>
#include <string>

class PicDAO : public BaseDAO {
public:
    std::list<PicDO> selectEnabled(int64_t enterpriseId, int type);
};