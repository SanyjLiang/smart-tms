#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/19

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
#include "dao/driver-cost/EtcPayRepository.h"
#include "domain/dto/driver-cost/EtcPayDTO.h"
#include <functional>
#include <stdexcept>

// 可向客户端展示的业务校验结果，与数据库内部异常分开处理。
class EtcPayBusinessError : public std::runtime_error
{
public:
    explicit EtcPayBusinessError(const std::string& message) : std::runtime_error(message) {}
};

class EtcPayService
{
public:
    explicit EtcPayService(EtcPayRepository& repository, std::function<int64_t()> idGenerator = {});
    EtcPayDTO::Wrapper addEtcPay(const EtcPayAddDTO::Wrapper& dto, int64_t driverId);
    EtcPayDTO::Wrapper modifyEtcPay(const EtcPayModifyDTO::Wrapper& dto, int64_t driverId);

private:
    EtcPayRepository& repository;
    std::function<int64_t()> idGenerator;
    EtcDriverInfo checkDriver(int64_t driverId);
    EtcCategoryInfo checkReferences(const EtcPayDO& expense);
    static EtcPayDTO::Wrapper toDTO(const EtcPayDO& expense);
};
