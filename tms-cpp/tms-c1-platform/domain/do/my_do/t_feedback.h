#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: [Author Name]
 @Date: [YYYY/MM/DD HH:MM:SS]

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
#ifndef _FEEDBACKDO_H_
#define _FEEDBACKDO_H_

#include "../DoInclude.h"

class FeedbackDO : public BaseDO {
    // 反馈内容
    MYSQL_SYNTHESIZE(std::string, content, Content);
    // 图片路径
    MYSQL_SYNTHESIZE(std::string, image, Image);

public:
    FeedbackDO() : BaseDO("t_feedback") {
        MYSQL_ADD_FIELD("content", "s", content);
        MYSQL_ADD_FIELD("image", "s", image);
    }
};

typedef std::shared_ptr<FeedbackDO> PtrFeedbackDO;

#endif // !_FEEDBACKDO_H_
