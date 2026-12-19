#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/24 10:50:10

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
#ifndef _FEEDBACK_DAO_
#define _FEEDBACK_DAO_
#include <sstream>
#include "BaseDAO.h"
#include "../../domain/do/my_do/t_feedback.h"

//定义意见反馈DAO类
class FeedbackDAO : public BaseDAO {
public:
	//插入一条反馈，主键由业务层生成后显式写入（t_feedback.feedback_id 非自增）
	int insertFeedback(const FeedbackDO& data);
};

#endif
