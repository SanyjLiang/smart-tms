#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/20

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

#include "domain/dto/vehicle/VehicleAddDTO.h"
#include "domain/dto/vehicle/VehicleModifyDTO.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/NoDataJsonVO.h"

#include "domain/dto/vehicle/VehicleDTO.h"
#include "domain/dto/vehicle/VehicleDetailDTO.h"
#include "domain/vo/vehicle/VehicleOperationVO.h"
#include "domain/query/vehicle/VehicleQuery.h"
#include "domain/vo/vehicle/VehicleVO.h"
#include "domain/vo/vehicle/VehicleDetailVO.h"
#include "controller/vehicle/VehicleManagementRequest.h"
#include "domain/dto/PayloadDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

class VehicleController : public oatpp::web::server::api::ApiController
{
    // 定义控制器访问入口，使用项目统一的令牌认证。
    API_ACCESS_DECLARE(VehicleController);

public:
    // 定义新增车辆接口的说明、请求体及成功响应示例。
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("vehicle.add.summary"), addVehicle,
        NoDataJsonVO::Wrapper, ZH_WORDS_GETTER("vehicle.tag"),
        info->description = ZH_WORDS_GETTER("vehicle.add.description");
        // 控制器自行解析请求体，因此这里显式向 Swagger 声明 JSON 类型。
        info->body.name = "dto";
        info->body.required = true;
        info->body.type = VehicleAddDTO::Wrapper::Class::getType();
        info->bodyContentType = "application/json";
        info->body.addExample("example", createAddVehicleExample());
        info->responses.at(Status::CODE_200).addExample("success", createAddVehicleSuccess());
    );

    // 绑定新增车辆路由，将原始请求和已验证的登录凭证交给处理函数。
    API_HANDLER_ENDPOINT_OPTION_AUTH(
        API_M_POST, "/vehicle/add-vehicle", addVehicle,
        REQUEST(std::shared_ptr<IncomingRequest>, request),
        return handleAddVehicle(request, authObject->getPayload());
    );

    // 按车辆主键提交有变更的字段，复用现有车辆控制器的注册。
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("vehicle.modify.summary"), modifyVehicle,
        StringJsonVO::Wrapper, ZH_WORDS_GETTER("vehicle.tag"),
        info->description = ZH_WORDS_GETTER("vehicle.modify.description");
        info->body.name = "dto";
        info->body.required = true;
        info->body.type = VehicleModifyDTO::Wrapper::Class::getType();
        info->bodyContentType = "application/json";
        auto example = VehicleModifyDTO::createShared();
        example->vehicleId = 2001;
        example->businessMode = 1;
        example->vehicleNumber = ZH_WORDS_GETTER("vehicle.example.vehicle-number");
        example->shorthand = "G23";
        info->body.addExample("example", example);
        info->responses.at(Status::CODE_200).addExample("success", createModifyVehicleResponse());
    );
    API_HANDLER_ENDPOINT_OPTION_AUTH(
        API_M_PUT, "/vehicle/modify-vehicle", modifyVehicle,
        REQUEST(std::shared_ptr<IncomingRequest>, request),
        return handleModifyVehicle(request, authObject->getPayload());
    );

    ENDPOINT_INFO(removeVehicle)
    {
        API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("vehicle.remove"), VehicleOperationVO::Wrapper, ZH_WORDS_GETTER("vehicle.tag"));
        vehicleManagementRequest::describeWriteAuthorization(*info);
        info->description = ZH_WORDS_GETTER("vehicle.removeDescription");
        auto request = VehicleRemoveDTO::createShared();
        request->vehicleIdList = {2001, 2002};
        info->addConsumes<VehicleRemoveDTO::Wrapper>("application/json").addExample("default", request);
        auto& response = info->responses[Status::CODE_200];
        response.addExample("success", VehicleOperationVO::createShared());
        using namespace vehicleManagementRequest;
        addErrorExample(*info, Status::CODE_400, "vehicle.management.ids");
        addErrorExample(*info, Status::CODE_403, "vehicle.management.forbidden");
        addErrorExample(*info, Status::CODE_404, "vehicle.management.not-found");
        addErrorExample(*info, Status::CODE_409, "vehicle.management.has-waybill");
        addErrorExample(*info, Status::CODE_500, "vehicle.management.server-error");
    }
    API_HANDLER_ENDPOINT_OPTION(API_M_DEL, "/vehicle/remove-vehicle", removeVehicle,
        REQUEST(std::shared_ptr<IncomingRequest>, request),
        return execRemoveVehicle(request););

    ENDPOINT_INFO(auditVehicle)
    {
        API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("vehicle.audit"), VehicleOperationVO::Wrapper, ZH_WORDS_GETTER("vehicle.tag"));
        vehicleManagementRequest::describeWriteAuthorization(*info);
        info->description = ZH_WORDS_GETTER("vehicle.auditDescription");
        auto approval = VehicleAuditDTO::createShared();
        approval->vehicleIdList = {2001, 2002};
        approval->auditStatus = 2;
        approval->auditRemark = ZH_WORDS_GETTER("vehicle.approvalRemark");
        auto rejection = VehicleAuditDTO::createShared();
        rejection->vehicleIdList = {2001};
        rejection->auditStatus = 3;
        rejection->auditRemark = ZH_WORDS_GETTER("vehicle.rejectionRemark");
        auto& body = info->addConsumes<VehicleAuditDTO::Wrapper>("application/json");
        body.addExample("approve", approval);
        body.addExample("reject", rejection);
        auto& response = info->responses[Status::CODE_200];
        response.addExample("success", VehicleOperationVO::createShared());
        using namespace vehicleManagementRequest;
        addErrorExample(*info, Status::CODE_400, "vehicle.management.audit-status");
        addErrorExample(*info, Status::CODE_403, "vehicle.management.forbidden");
        addErrorExample(*info, Status::CODE_404, "vehicle.management.not-found");
        addErrorExample(*info, Status::CODE_409, "vehicle.management.audit-conflict");
        addErrorExample(*info, Status::CODE_500, "vehicle.management.server-error");
    }
    API_HANDLER_ENDPOINT_OPTION(API_M_PUT, "/vehicle/modify-audit", auditVehicle,
        REQUEST(std::shared_ptr<IncomingRequest>, request),
        return execAuditVehicle(request););

    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("vehicle.query-all.summary"), queryAllVehicle,
        VehiclePageJsonVO::Wrapper, ZH_WORDS_GETTER("vehicle.tag"),
        using namespace oatpp;
        API_DEF_QUERY_PARAM_BUILD(VehicleQuery);
    );

    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET ,
        "/vehicle" ,
        queryAllVehicle ,
        VehicleQuery ,
        executeQueryAll(query , authObject->getPayload())
    );

	// Query vehicle detail.
	ENDPOINT_INFO(queryVehicleById)
	{
		API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("vehicle.detail.summary") , VehicleDetailVO::Wrapper , ZH_WORDS_GETTER("vehicle.tag"));
		info->description = ZH_WORDS_GETTER("vehicle.detail.description");
		auto& vehicleId = info->queryParams["vehicleId"];
		vehicleId.description = ZH_WORDS_GETTER("vehicle.detail.field.vehicle-id");
		vehicleId.required = true;
		vehicleId.addExample("example" , oatpp::Int64(2001));
		info->responses.at(Status::CODE_200).addExample("success", createVehicleDetailExample());
	}
	API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/vehicle/query-by-id", queryVehicleById,
		QUERY(oatpp::String, vehicleId), return execQueryById(vehicleId, authObject->getPayload()););

private:
	VehiclePageJsonVO::Wrapper executeQueryAll(
        const VehicleQuery::Wrapper& query, const PayloadDTO& payload);
	static VehicleDetailVO::Wrapper createVehicleDetailExample();
	std::shared_ptr<OutgoingResponse> execQueryById(const oatpp::String& vehicleId, const PayloadDTO& actor);

    // JWT 中的平台员工类型，只允许此角色新增车辆。
    static constexpr v_int32 EMPLOYEE_USER_TYPE = 1;

    // 解析请求、校验员工身份和表单后提交新增车辆。
    std::shared_ptr<OutgoingResponse> handleAddVehicle(
        const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& payload);
    std::shared_ptr<OutgoingResponse> handleModifyVehicle(
        const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& payload);

    // 构造包含挂车、司机和已上传附件的 Swagger 请求示例。
    static VehicleAddDTO::Wrapper createAddVehicleExample();

    static NoDataJsonVO::Wrapper createAddVehicleSuccess();
    static StringJsonVO::Wrapper createModifyVehicleResponse();

    std::shared_ptr<OutgoingResponse> execRemoveVehicle(const std::shared_ptr<IncomingRequest>& request);
    std::shared_ptr<OutgoingResponse> execAuditVehicle(const std::shared_ptr<IncomingRequest>& request);
};

#include OATPP_CODEGEN_END(ApiController)
