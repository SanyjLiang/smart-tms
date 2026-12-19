#pragma once
// 1 导入必须头文件
#include "oatpp/web/client/ApiClient.hpp"
#include "ApiHelper.h"

#include"domain/dto/waybill/useSystemlogDTO.h"

namespace useSystemlogAPI {
	class SyslogApiClient : public oatpp::web::client::ApiClient // 2 继承这个类
	{
		// 3 定义ApiClient控制器使用宏---开始
#include OATPP_CODEGEN_BEGIN(ApiClient)

	// 4 初始化定义
		API_CLIENT_INIT(SyslogApiClient);

		// 5 使用API_CALL或API_CALL_ASYNC声明调用服务接口
		// BODY_DTO(Type, name),Type指定请求体（JSON）应该被反序列化成的 C++ 目标类型,
		// name	声明一个变量名，用于在后续代码中接收和访问反序列化后的 DTO 对象。
		
		//新增单据日志
		API_CALL(API_M_POST, "syslog/data/tracer/log/add", addDataTracerLog, API_HANDLER_AUTN_HEADER,
			BODY_DTO(Object<useSystemLogApiDTO::DataTracerDTO>, datalogDto));
		//新增操作日志
		API_CALL(API_M_POST, "syslog/operate-log/add", addOperateLog, API_HANDLER_AUTN_HEADER,
			BODY_DTO(Object<useSystemLogApiDTO::OperatorLogAddDTO>, operatelogDto));

#include OATPP_CODEGEN_END(ApiClient)
		// 3 取消ApiClient控制器使用宏---结束
	};
}