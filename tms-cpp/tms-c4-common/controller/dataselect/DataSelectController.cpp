/*
 Copyright Zero One Star. All rights reserved.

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

#include "stdafx.h"
#include "DataSelectController.h"
#include "service/dataselect/DataSelectService.h"

#include "controller/QueryParameter.h"
#include <charconv>
#include <cstdint>
#include <system_error>

namespace
{
    template<class Integer>
    bool readInteger(const oatpp::web::protocol::http::QueryParams& params, const char* name, Integer& field)
    {
        oatpp::String raw;
        if (!queryParameter::read(params, name, raw).empty()) return false;
        if (!raw) return true;
        auto number = field.getValue(0);
        const auto end = raw->data() + raw->size();
        const auto parsed = std::from_chars(raw->data(), end, number);
        if (parsed.ec != std::errc{} || parsed.ptr != end) return false;
        field = number;
        return true;
    }

    template<class Vo, class Dto>
    typename Vo::Wrapper parameterError()
    {
        auto vo = Vo::createShared();
        vo->init(oatpp::List<typename Dto::Wrapper>::createShared(), RS_PARAMS_INVALID);
        return vo;
    }
}

CarCostCategoryQuery::Wrapper DataSelectController::readCarCostCategoryQuery(const QueryParams& params)
{
    auto query = CarCostCategoryQuery::createShared();
    if (!readInteger(params, "costType", query->costType) || !readInteger(params, "payMode", query->payMode) ||
        !queryParameter::read(params, "keywords", query->keywords).empty()) return nullptr;
    return query;
}

DriverOilCardQuery::Wrapper DataSelectController::readDriverCardQuery(const QueryParams& params)
{
    auto query = DriverOilCardQuery::createShared();
    if (!readInteger(params, "driverId", query->driverId) || !readInteger(params, "enterpriseId", query->enterpriseId))
        return nullptr;
    return query;
}

namespace {
    const DataSelectService& dataSelectService()
    {
        static const DataSelectDAO dao;
        // 当前项目尚未确认可信的司机或平台员工数据权限约定。
        // 不能仅凭Token的通用id猜测权限；确认后在此注入可信的服务端授权策略。
        static const DataSelectService service(dao);
        return service;
    }

    template<class Vo, class Dto>
    typename Vo::Wrapper listResponse(oatpp::List<typename Dto::Wrapper> rows)
    {
        auto vo = Vo::createShared();
        vo->success(rows);
        return vo;
    }

    template<class Vo, class Dto>
    typename Vo::Wrapper listError(const ResultStatus& status)
    {
        auto vo = Vo::createShared();
        vo->init(oatpp::List<typename Dto::Wrapper>::createShared(), status);
        return vo;
    }
}

std::shared_ptr<DataSelectController::OutgoingResponse> DataSelectController::execQueryCarCostCategories(
    const CarCostCategoryQuery::Wrapper& query)
{
    if (!query || !query->validate().empty()) {
        return createDtoResponse(Status::CODE_200, parameterError<CarCostCategoryListVO, CarCostCategoryDTO>());
    }
    try {
        auto rows = dataSelectService().listCategories(query->costType.getValue(0), query->payMode.getValue(0), query->keywords.getValue(""));
        return createDtoResponse(Status::CODE_200, listResponse<CarCostCategoryListVO, CarCostCategoryDTO>(rows));
    }
    catch (const DataSelectDbUnavailable&) {
        return createDtoResponse(Status::CODE_503, listError<CarCostCategoryListVO, CarCostCategoryDTO>(RS_SERVER_BUSY));
    }
    catch (const DataSelectDbQueryFailed&) {
        return createDtoResponse(Status::CODE_500, listError<CarCostCategoryListVO, CarCostCategoryDTO>(RS_SERVER_ERROR));
    }
}

std::shared_ptr<DataSelectController::OutgoingResponse> DataSelectController::execQueryDriverOilCards(
    const DriverOilCardQuery::Wrapper& query, const PayloadDTO& caller)
{
    if (!query || !query->driverId || !*query->driverId) {
        return createDtoResponse(Status::CODE_200, parameterError<DriverOilCardListVO, DriverOilCardDTO>());
    }
    try {
        auto rows = dataSelectService().listOilCards(caller, *query->driverId, query->enterpriseId.getValue(0));
        return createDtoResponse(Status::CODE_200, listResponse<DriverOilCardListVO, DriverOilCardDTO>(rows));
    }
    catch (const DataSelectForbidden&) {
        return createDtoResponse(Status::CODE_403, listError<DriverOilCardListVO, DriverOilCardDTO>(RS_FORBIDDEN));
    }
    catch (const DataSelectDbUnavailable&) {
        return createDtoResponse(Status::CODE_503, listError<DriverOilCardListVO, DriverOilCardDTO>(RS_SERVER_BUSY));
    }
    catch (const DataSelectDbQueryFailed&) {
        return createDtoResponse(Status::CODE_500, listError<DriverOilCardListVO, DriverOilCardDTO>(RS_SERVER_ERROR));
    }
}

std::shared_ptr<DataSelectController::OutgoingResponse> DataSelectController::execQueryDriverBankCards(
    const DriverCardQuery::Wrapper& query, const PayloadDTO& caller)
{
    if (!query || !query->driverId || !*query->driverId) {
        return createDtoResponse(Status::CODE_200, parameterError<DriverBankCardListVO, DriverBankCardDTO>());
    }
    try {
        auto rows = dataSelectService().listBankCards(caller, *query->driverId);
        return createDtoResponse(Status::CODE_200, listResponse<DriverBankCardListVO, DriverBankCardDTO>(rows));
    }
    catch (const DataSelectForbidden&) {
        return createDtoResponse(Status::CODE_403, listError<DriverBankCardListVO, DriverBankCardDTO>(RS_FORBIDDEN));
    }
    catch (const DataSelectDbUnavailable&) {
        return createDtoResponse(Status::CODE_503, listError<DriverBankCardListVO, DriverBankCardDTO>(RS_SERVER_BUSY));
    }
    catch (const DataSelectDbQueryFailed&) {
        return createDtoResponse(Status::CODE_500, listError<DriverBankCardListVO, DriverBankCardDTO>(RS_SERVER_ERROR));
    }
}

// Swagger合成示例与 Service，DAO 调用分离，生成文档不查库。
CarCostCategoryListVO::Wrapper DataSelectController::exampleCarCostCategories()
{
    auto dto = CarCostCategoryDTO::createShared();
    dto->categoryId = 13;
    dto->categoryName = ZH_WORDS_GETTER("data-select.sample.repair");
    dto->costType = 10;
    dto->payMode = 1;
    auto rows = oatpp::List<CarCostCategoryDTO::Wrapper>::createShared();
    rows->push_back(dto);
    return listResponse<CarCostCategoryListVO, CarCostCategoryDTO>(rows);
}

DriverOilCardListVO::Wrapper DataSelectController::exampleDriverOilCards()
{
    auto dto = DriverOilCardDTO::createShared();
    dto->oilCardId = 2001;
    dto->oilCardNo = "0000000000000001";

    auto rows = oatpp::List<DriverOilCardDTO::Wrapper>::createShared();
    rows->push_back(dto);
    return listResponse<DriverOilCardListVO, DriverOilCardDTO>(rows);
}

DriverBankCardListVO::Wrapper DataSelectController::exampleDriverBankCards()
{
    auto dto = DriverBankCardDTO::createShared();
    dto->bankId = 3001;

    dto->bankName = ZH_WORDS_GETTER("data-select.sample.bank-name");

    auto rows = oatpp::List<DriverBankCardDTO::Wrapper>::createShared();
    rows->push_back(dto);
    return listResponse<DriverBankCardListVO, DriverBankCardDTO>(rows);
}
