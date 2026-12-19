#include "DriverOilCardListController.h"
#include "../../service/freedom/DriverOilCardListService.h"

DriverOilCardListVO::Wrapper
DriverOilCardListController::execDriverOilCardList(
	const PayloadDTO& payload)
{
	auto vo = DriverOilCardListVO::createShared();

	// 司机ID来自登录 Token，不能从客户端参数中获取
	const std::string driverId = payload.getId();

	// 调用 Service 查询业务数据
	vo->data = DriverOilCardListService().listByDriverId(driverId);

	return vo;
}