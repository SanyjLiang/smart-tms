#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/30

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
#include "BaseDAO.h"
#include "domain/do/pb/FeedbackDO.h"
#include "domain/do/pb/SystemConfigDO.h"

class MyDAO : public BaseDAO {
public:
    static MyDAO open();
    PtrSystemConfigDO selectAgreement(const std::string& key);
    PtrFeedbackDO selectFeedbackAuthor(std::int64_t id, const std::string& login);

private:
    MyDAO();
    MyDAO(const MyDAO&) = delete;
    MyDAO& operator=(const MyDAO&) = delete;
};
