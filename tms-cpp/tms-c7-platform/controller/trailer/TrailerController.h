#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/21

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

#include "domain/dto/trailer/TrailerAddDTO.h"
#include "domain/dto/trailer/TrailerAuditDTO.h"
#include "domain/dto/trailer/TrailerModifyDTO.h"
#include "domain/vo/NoDataJsonVO.h"

#include "domain/query/trailer/TrailerQuery.h"
#include "domain/vo/trailer/TrailerVO.h"
#include "controller/vehicle/VehicleManagementRequest.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

class TrailerController : public oatpp::web::server::api::ApiController
{
    // 定义控制器访问入口，使用项目统一的令牌认证。
    API_ACCESS_DECLARE(TrailerController);

public:
    // 声明新增挂车的 JSON 请求体及 Swagger 请求、响应示例。
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("trailer.add.summary"), addTrailer,
        NoDataJsonVO::Wrapper, ZH_WORDS_GETTER("trailer.tag"),
        info->description = ZH_WORDS_GETTER("trailer.add.description");
        info->body.name = "dto";
        info->body.required = true;
        info->body.type = TrailerAddDTO::Wrapper::Class::getType();
        info->bodyContentType = "application/json";
        info->body.addExample("example", createAddTrailerExample());
        info->responses.at(Status::CODE_200).addExample("success", createTrailerSuccessResponse());
    );

    // 使用带鉴权的项目封装注册路由，并保留参数和权限错误响应。
    API_HANDLER_ENDPOINT_OPTION_AUTH(
        API_M_POST, "/trailer/add-trailer", addTrailer,
        REQUEST(std::shared_ptr<IncomingRequest>, request),
        return handleAddTrailer(request, authObject->getPayload());
    );

    ENDPOINT_INFO(queryAllTrailers)
    {
        using namespace oatpp;
        API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("trailer.list"), TrailerPageVO::Wrapper, ZH_WORDS_GETTER("trailer.tag"));
        info->description = ZH_WORDS_GETTER("trailer.listDescription");
        API_DEF_QUERY_PARAM_BUILD(TrailerQuery);
        info->queryParams["pageIndex"].required = false;
        info->queryParams["pageSize"].required = false;
        auto page = TrailerPageDTO::createShared();
        page->initAll(1, 10, 1, 1, {TrailerDTO::createShared()});
        auto success = TrailerPageVO::createShared();
        success->success(page);
        auto& response = info->responses[Status::CODE_200];
        response.addExample("success", success);
        using namespace vehicleManagementRequest;
        addErrorExample(*info, Status::CODE_400, "trailer.management.pagination");
        addErrorExample(*info, Status::CODE_403, "vehicle.management.forbidden");
        addErrorExample(*info, Status::CODE_500, "vehicle.management.server-error");
    }
    API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/trailer/query-all", queryAllTrailers,
        QUERIES(QueryParams, queryParams), return execQueryAll(queryParams, authObject->getPayload()););

    ENDPOINT_INFO(queryTrailerById)
    {
        API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("trailer.detail"), TrailerDetailVO::Wrapper, ZH_WORDS_GETTER("trailer.tag"));
        info->description = ZH_WORDS_GETTER("trailer.detailDescription");
        auto& bracketId = info->queryParams.add<oatpp::Int64>("bracketId");
        bracketId.required = true;
        bracketId.description = ZH_WORDS_GETTER("trailer.query-field.bracketId");
        bracketId.addExample("example", oatpp::Int64(1001));
        auto detail = TrailerDetailDTO::createShared();
        auto commercial = TrailerInsuranceDTO::createShared();
        auto compulsory = TrailerInsuranceDTO::createShared();
        compulsory->insuranceId = 502;
        compulsory->insuranceType = 2;
        compulsory->policyNumber = "POL-2026-0502";
        compulsory->insuranceAmount = 200000;
        compulsory->policyInsuranceAmount = 1100;
        detail->insuranceList = {commercial, compulsory};
        auto success = TrailerDetailVO::createShared();
        success->success(detail);
        auto& response = info->responses[Status::CODE_200];
        response.addExample("success", success);
        using namespace vehicleManagementRequest;
        addErrorExample(*info, Status::CODE_400, "trailer.error.bracket-id");
        addErrorExample(*info, Status::CODE_403, "vehicle.management.forbidden");
        addErrorExample(*info, Status::CODE_404, "trailer.management.not-found");
        addErrorExample(*info, Status::CODE_500, "vehicle.management.server-error");
    }
    API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/trailer/query-by-id", queryTrailerById,
        QUERIES(QueryParams, queryParams), return execQueryById(queryParams, authObject->getPayload()););

    // 修改接口接收详情中的主键和编辑页的完整表单。
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("trailer.modify.summary"), modifyTrailer,
        NoDataJsonVO::Wrapper, ZH_WORDS_GETTER("trailer.tag"),
        info->description = ZH_WORDS_GETTER("trailer.modify.description");
        info->body.name = "dto";
        info->body.required = true;
        info->body.type = TrailerModifyDTO::Wrapper::Class::getType();
        info->bodyContentType = "application/json";
        info->body.addExample("example", createModifyTrailerExample());
        info->responses.at(Status::CODE_200).addExample("success", createTrailerSuccessResponse());
    );
    API_HANDLER_ENDPOINT_OPTION_AUTH(
        API_M_PUT, "/trailer/modify-trailer", modifyTrailer,
        REQUEST(std::shared_ptr<IncomingRequest>, request),
        return handleModifyTrailer(request, authObject->getPayload());
    );

    // 审核通过和驳回共用一个路由，在 Swagger 分别展示请求示例。
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("trailer.audit.summary"), auditTrailer,
        NoDataJsonVO::Wrapper, ZH_WORDS_GETTER("trailer.tag"),
        info->description = ZH_WORDS_GETTER("trailer.audit.description");
        vehicleManagementRequest::describeWriteAuthorization(*info);
        info->body.name = "dto";
        info->body.required = true;
        info->body.type = TrailerAuditDTO::Wrapper::Class::getType();
        info->bodyContentType = "application/json";
        auto approved = TrailerAuditDTO::createShared();
        approved->bracketId = EXAMPLE_BRACKET_ID;
        approved->auditStatus = AUDIT_APPROVED;
        info->body.addExample("approved", approved);
        auto rejected = TrailerAuditDTO::createShared();
        rejected->bracketId = EXAMPLE_BRACKET_ID;
        rejected->auditStatus = AUDIT_REJECTED;
        rejected->auditRemark = ZH_WORDS_GETTER("trailer.example.audit-remark");
        info->body.addExample("rejected", rejected);
        info->responses.at(Status::CODE_200).addExample("success", createTrailerSuccessResponse());
        vehicleManagementRequest::addErrorExample(*info, Status::CODE_400, "trailer.error.audit-status");
        vehicleManagementRequest::addErrorExample(*info, Status::CODE_403, "vehicle.management.forbidden");
        vehicleManagementRequest::addErrorExample(*info, Status::CODE_404, "trailer.management.not-found");
        vehicleManagementRequest::addErrorExample(*info, Status::CODE_409, "vehicle.management.audit-conflict");
        vehicleManagementRequest::addErrorExample(*info, Status::CODE_500, "vehicle.management.server-error");
    );
    API_HANDLER_ENDPOINT_OPTION(
        API_M_PUT, "/trailer/modify-audit", auditTrailer,
        REQUEST(std::shared_ptr<IncomingRequest>, request),
        return execAuditTrailer(request);
    );

private:
    // JWT 中的平台员工类型。
    static constexpr v_int32 EMPLOYEE_USER_TYPE = 1;
    static constexpr v_int32 AUDIT_APPROVED = 2;
    static constexpr v_int32 AUDIT_REJECTED = 3;
    static constexpr v_int64 EXAMPLE_BRACKET_ID = 1001;

    std::shared_ptr<OutgoingResponse> handleAddTrailer(
        const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& payload);
    std::shared_ptr<OutgoingResponse> handleModifyTrailer(
        const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& payload);
    std::shared_ptr<OutgoingResponse> execAuditTrailer(const std::shared_ptr<IncomingRequest>& request);

    template<class Body, class Validate, class Action>
    std::shared_ptr<OutgoingResponse> handleTrailerWrite(
        const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& payload,
        const char* content, const char* url, const char* method, std::int32_t operateType,
        Validate validate, Action action);

    template<class Body, class Validate>
    std::shared_ptr<OutgoingResponse> handleTrailerRequest(
        const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& payload, Validate validate);

    // 返回首个参数错误的提示，校验通过时返回空值。
    static oatpp::String validateTrailerForm(const TrailerAddDTO& trailer);
    static oatpp::String validateModifyTrailer(const TrailerModifyDTO& trailer);
    static oatpp::String validateAuditTrailer(const TrailerAuditDTO& trailer);

    static TrailerAddDTO::Wrapper createAddTrailerExample();
    static TrailerModifyDTO::Wrapper createModifyTrailerExample();
    static NoDataJsonVO::Wrapper createTrailerSuccessResponse();

    std::shared_ptr<OutgoingResponse> execQueryAll(const QueryParams& params, const PayloadDTO& payload);
    std::shared_ptr<OutgoingResponse> execQueryById(const QueryParams& params, const PayloadDTO& payload);
};

#include OATPP_CODEGEN_END(ApiController)
