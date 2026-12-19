/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yi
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
#ifndef _DICT_VALUE_DAO_H_
#define _DICT_VALUE_DAO_H_
#include <cstdint>
#include <string>
#include "BaseDAO.h"
#include <list>
#include "domain/do/common/dataselection/DictValueDO.h"

class DictValueDAO : public BaseDAO
{
public:
    PtrDictValueDO queryById(int64_t dictValueId);
    std::list<PtrDictValueDO> queryByKeyId(int64_t dictKeyId);
    // Values of one dictionary selected by its key code, keyword is optional
    std::list<PtrDictValueDO> queryByKeyCode(const std::string& keyCode, const std::string& keyword);
    // Values of every dictionary, keyword is optional
    std::list<PtrDictValueDO> queryAllValues(const std::string& keyword);
};

#endif // !_DICT_VALUE_DAO_H_
