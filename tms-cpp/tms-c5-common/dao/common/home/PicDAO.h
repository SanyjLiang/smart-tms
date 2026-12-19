/*
 Copyright Zero One Star. All rights reserved.

 @Author: Youmingbigan
 @Date: 2026/11/28

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#ifndef _PIC_DAO_H_
#define _PIC_DAO_H_
#include <cstdint>
#include "BaseDAO.h"
#include <list>
#include <string>

class PicDAO : public BaseDAO
{
public:
    struct PicRow
    {
        uint64_t picId = 0;
        std::string title;
        std::string imgKey;
        int sequence = 0;
    };

    std::list<PicRow> queryActive(int type, int64_t enterpriseId);
};

#endif // !_PIC_DAO_H_
