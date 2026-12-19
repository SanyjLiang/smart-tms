#pragma once
#ifndef _FEEDBACK_SERVICE_
#define _FEEDBACK_SERVICE_
#include <cstdint>
#include <string>
#include "domain/dto/my_dto/feedbackdto.h"
#include "domain/dto/PayloadDTO.h"

class FeedbackService {
public:
    //提交意见反馈：组装 DO 并写入 t_feedback，返回新记录的主键字符串
    std::string submit(const FeedbackSubmitDTO::Wrapper& dto, const PayloadDTO& payload);
};

#endif // !_FEEDBACK_SERVICE_
