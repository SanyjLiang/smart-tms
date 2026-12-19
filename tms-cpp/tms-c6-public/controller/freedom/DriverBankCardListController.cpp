#include "DriverBankCardListController.h"
#include "../../service/freedom/DriverBankCardListService.h"

DriverBankCardListVO::Wrapper
DriverBankCardListController::execDriverBankCardList(
	const PayloadDTO& payload)
{
	auto vo = DriverBankCardListVO::createShared();

	// 司机ID来自登录 Token，不接受客户端传入，避免用自己的 Token 查别人的银行卡
	const std::string driverId = payload.getId();

	vo->data =
		DriverBankCardListService().listByDriverId(driverId);

	return vo;
}