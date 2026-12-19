#pragma once
#ifndef _ORDER_DTO_
#define _ORDER_DTO_
#include "../../GlobalInclude.h"
#include <cctype>

#include OATPP_CODEGEN_BEGIN(DTO)
/**
  * 订单货物明细数据传输对象
 */
class OrderGoodsDTO : public oatpp::DTO
{
	DTO_INIT(OrderGoodsDTO, DTO);
	// 货物名称
	API_DTO_FIELD_DEFAULT(String, goodsName, ZH_WORDS_GETTER("order.field.goodsName"));
	// 货物类型
	API_DTO_FIELD_DEFAULT(String, goodsType, ZH_WORDS_GETTER("order.field.goodsType"));
	// 货物单位
	API_DTO_FIELD_DEFAULT(Int32, goodsUnit, ZH_WORDS_GETTER("order.field.goodsUnit"));
	// 货物量
	API_DTO_FIELD_DEFAULT(Float64, goodsQuantity, ZH_WORDS_GETTER("order.field.goodsQuantity"));
	// 货物剩余量（仅详情返回）
	API_DTO_FIELD_DEFAULT(Float64, goodsRemain, ZH_WORDS_GETTER("order.field.goodsRemain"));
	// 备注
	API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("order.field.goodsRemark"));
};

/**
  * 订单线路明细数据传输对象（对应 t_order_path）
 */
class OrderPathDTO : public oatpp::DTO
{
	DTO_INIT(OrderPathDTO, DTO);
	// 路线类型：1 提箱 / 2 装货 / 3 卸货 / 4 还箱
	API_DTO_FIELD_DEFAULT(Int32, type, ZH_WORDS_GETTER("order.field.pathType"));
	// 省份名称
	API_DTO_FIELD_DEFAULT(String, provinceName, ZH_WORDS_GETTER("order.field.provinceName"));
	// 城市名称
	API_DTO_FIELD_DEFAULT(String, cityName, ZH_WORDS_GETTER("order.field.cityName"));
	// 区县名称
	API_DTO_FIELD_DEFAULT(String, districtName, ZH_WORDS_GETTER("order.field.districtName"));
	DTO_FIELD(String, province);
	DTO_FIELD(String, city);
	DTO_FIELD(String, district);
	// 详细地址
	API_DTO_FIELD_DEFAULT(String, address, ZH_WORDS_GETTER("order.field.address"));
	// 联系人
	API_DTO_FIELD_DEFAULT(String, contactName, ZH_WORDS_GETTER("order.field.contactName"));
	// 联系电话
	API_DTO_FIELD_DEFAULT(String, contactPhone, ZH_WORDS_GETTER("order.field.contactPhone"));
};

/**
  * 订单新增数据传输对象
 */
class OrderAddDTO : public oatpp::DTO
{
	DTO_INIT(OrderAddDTO, DTO);
	API_DTO_FIELD_REQUIRE(Int64, shipperId, ZH_WORDS_GETTER("order.field.shipperId"), true);
	// 本单调度员
	API_DTO_FIELD_REQUIRE(Int64, scheduleId, ZH_WORDS_GETTER("order.field.scheduleId"), true);
	// 运输类型
	API_DTO_FIELD_REQUIRE(Int32, businessTypeCode, ZH_WORDS_GETTER("order.field.businessTypeCode"), true);
	// 业务类型
	API_DTO_FIELD_DEFAULT(Int64, containerBusinessTypeId, ZH_WORDS_GETTER("order.field.containerBusinessTypeId"));
	// 柜型
	API_DTO_FIELD_DEFAULT(Int64, cabinetId, ZH_WORDS_GETTER("order.field.cabinetId"));
	// 装货时间
	API_DTO_FIELD_DEFAULT(String, loadTime, ZH_WORDS_GETTER("order.field.loadTime"));
	// 卸货时间
	API_DTO_FIELD_DEFAULT(String, unloadTime, ZH_WORDS_GETTER("order.field.unloadTime"));
	// 最迟提箱时间
	API_DTO_FIELD_DEFAULT(String, latestPackingTime, ZH_WORDS_GETTER("order.field.latestPackingTime"));
	// 客户联系人
	API_DTO_FIELD_DEFAULT(String, shipperContact, ZH_WORDS_GETTER("order.field.shipperContact"));
	// 客户订单号
	API_DTO_FIELD_DEFAULT(String, shipperOrderNumber, ZH_WORDS_GETTER("order.field.shipperOrderNumber"));
	// 所属区域
	API_DTO_FIELD_DEFAULT(String, areaId, ZH_WORDS_GETTER("order.field.areaId"));
	// 运输距离
	API_DTO_FIELD_DEFAULT(Int64, distance, ZH_WORDS_GETTER("order.field.distance"));
	// 税点(%)
	API_DTO_FIELD_DEFAULT(Int32, taxPoint, ZH_WORDS_GETTER("order.field.taxPoint"));
	// 应收运价（元/车）
	API_DTO_FIELD_DEFAULT(Float64, singleTripReceiveAmount, ZH_WORDS_GETTER("order.field.singleTripReceiveAmount"));
	// 应付运价（元/车）
	API_DTO_FIELD_DEFAULT(Float64, singleTripFreightAmount, ZH_WORDS_GETTER("order.field.singleTripFreightAmount"));
	// 备注（140 字以内）
	API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("order.field.remark"));
	// 数据校验：返回空串表示通过，否则返回第一条错误提示
	API_DTO_FIELD_DEFAULT(List<OrderGoodsDTO::Wrapper>, goods, ZH_WORDS_GETTER("order.field.goods"));
	// 数据校验：返回空串表示通过，否则返回第一条错误提示
	API_DTO_FIELD_DEFAULT(List<OrderPathDTO::Wrapper>, paths, ZH_WORDS_GETTER("order.field.paths"));
	// 数据校验：返回空串表示通过，否则返回第一条错误提示
	CC_SYNTHESIZE(const PayloadDTO*, _payload, Payload);
public:
	// 数据校验：返回空串表示通过，否则返回第一条错误提示
	std::string validate() {
		if (!shipperId || shipperId.getValue(0) <= 0)
			return "shipperId invalidate.";
		if (!scheduleId || scheduleId.getValue(0) <= 0)
			return "scheduleId invalidate.";
		if (!businessTypeCode)
			return "businessTypeCode invalidate.";
		if (containerBusinessTypeId && containerBusinessTypeId.getValue(0) <= 0)
			return "containerBusinessTypeId invalidate.";
		if (cabinetId && cabinetId.getValue(0) <= 0)
			return "cabinetId invalidate.";
		if (distance && distance.getValue(0) < 0)
			return "distance invalidate.";
		if (taxPoint && (taxPoint.getValue(0) < 0 || taxPoint.getValue(0) > 100))
			return "taxPoint invalidate.";
		if (singleTripReceiveAmount && singleTripReceiveAmount.getValue(0.0) < 0)
			return "singleTripReceiveAmount invalidate.";
		if (singleTripFreightAmount && singleTripFreightAmount.getValue(0.0) < 0)
			return "singleTripFreightAmount invalidate.";
		if (remark && remark->length() > 140)
			return "remark is too long.";
		if (loadTime && !isValidDateTime(loadTime))
			return "loadTime invalidate.";
		if (unloadTime && !isValidDateTime(unloadTime))
			return "unloadTime invalidate.";
		if (latestPackingTime && !isValidDateTime(latestPackingTime))
			return "latestPackingTime invalidate.";
		if (loadTime && unloadTime && loadTime->compare(unloadTime->c_str()) > 0)
			return "loadTime must be earlier than unloadTime.";
		if (!goods.get() || goods->size() == 0)
			return "goods invalidate.";
		for (auto& one : *goods.get())
		{
			if (!one || !one->goodsName || one->goodsName->empty())
				return "goodsName invalidate.";
			if (!one->goodsQuantity || one->goodsQuantity.getValue(0.0) <= 0)
				return "goodsQuantity invalidate.";
		}
		if (!paths.get() || paths->size() == 0)
			return "paths invalidate.";
		for (auto& one : *paths.get())
		{
			if (!one || !one->type || one->type.getValue(0) < 1 || one->type.getValue(0) > 4)
				return "pathType invalidate.";
		}
		return "";
	}
public:
	// 校验时间字段格式，要求 yyyy-MM-dd HH:mm:ss
	static bool isValidDateTime(const String& value)
	{
		if (!value)
			return false;
		const std::string text(value->c_str());
		if (text.size() != 19)
			return false;
		for (size_t i = 0; i < text.size(); ++i)
		{
			if (i == 4 || i == 7 || i == 10 || i == 13 || i == 16)
				continue;
			if (!isdigit(static_cast<unsigned char>(text[i])))
				return false;
		}
		return text[4] == '-' && text[7] == '-' && text[10] == ' '
			&& text[13] == ':' && text[16] == ':';
	}
};

/**
  * 订单详情数据传输对象
 */
/**
 * 订单费用
 */
class OrderCostDTO : public oatpp::DTO
{
	DTO_INIT(OrderCostDTO, DTO);
	DTO_FIELD(Int64, orderCostId);
	DTO_FIELD(Int64, costItemId);
	DTO_FIELD(Int32, costItemType);
	DTO_FIELD(Int32, category);
	DTO_FIELD(String, costItemName);
	DTO_FIELD(Float64, costAmount);
};

/**
 * 订单派车分配
 */
class OrderAssignmentDTO : public oatpp::DTO
{
	DTO_INIT(OrderAssignmentDTO, DTO);
	DTO_FIELD(Int64, waybillId);
	DTO_FIELD(String, waybillNumber);
	DTO_FIELD(Int64, driverId);
	DTO_FIELD(String, driverName);
	DTO_FIELD(Int64, vehicleId);
	DTO_FIELD(String, vehicleNumber);
};
class OrderDetailDTO : public OrderAddDTO
{
	DTO_INIT(OrderDetailDTO, OrderAddDTO);
	// 订单编号
	API_DTO_FIELD_DEFAULT(Int64, orderId, ZH_WORDS_GETTER("order.field.orderId"));
	// 订单号
	API_DTO_FIELD_DEFAULT(String, orderNo, ZH_WORDS_GETTER("order.field.orderNo"));
	DTO_FIELD(Int32, orderType);
	DTO_FIELD(String, orderTypeName);
	DTO_FIELD(String, creatorName);
	// 订单状态
	API_DTO_FIELD_DEFAULT(Int32, status, ZH_WORDS_GETTER("order.field.status"));
	// 订单状态名称
	API_DTO_FIELD_DEFAULT(String, statusName, ZH_WORDS_GETTER("order.field.statusName"));
	// 货主简称
	API_DTO_FIELD_DEFAULT(String, shipperName, ZH_WORDS_GETTER("order.field.shipperName"));
	// 调度员姓名
	API_DTO_FIELD_DEFAULT(String, scheduleName, ZH_WORDS_GETTER("order.field.scheduleName"));
	// 分配状态：0 未分配 / 1 已分配
	API_DTO_FIELD_DEFAULT(Int32, scheduleFlag, ZH_WORDS_GETTER("order.field.scheduleFlag"));
	// 订单所属公司
	API_DTO_FIELD_DEFAULT(String, enterpriseName, ZH_WORDS_GETTER("order.field.enterpriseName"));
	DTO_FIELD(String, companyName);
	DTO_FIELD(String, updateTime);
	// 创建人
	API_DTO_FIELD_DEFAULT(String, createUserName, ZH_WORDS_GETTER("order.field.createUserName"));
	// 创建时间
	API_DTO_FIELD_DEFAULT(String, createTime, ZH_WORDS_GETTER("order.field.createTime"));
	// 可用操作（复制/编辑/分配）
	DTO_FIELD(List<OrderCostDTO::Wrapper>, costs);
	DTO_FIELD(List<OrderAssignmentDTO::Wrapper>, assignments);
};

/**
  * 订单列表数据传输对象
 */
class OrderListDTO : public oatpp::DTO
{
	DTO_INIT(OrderListDTO, DTO);
	// 订单编号
	API_DTO_FIELD_DEFAULT(Int64, orderId, ZH_WORDS_GETTER("order.field.orderId"));
	// 订单号
	API_DTO_FIELD_DEFAULT(String, orderNo, ZH_WORDS_GETTER("order.field.orderNo"));
	DTO_FIELD(Int32, orderType);
	DTO_FIELD(String, orderTypeName);
	DTO_FIELD(String, creatorName);
	// 订单状态
	API_DTO_FIELD_DEFAULT(Int32, status, ZH_WORDS_GETTER("order.field.status"));
	// 订单状态名称
	API_DTO_FIELD_DEFAULT(String, statusName, ZH_WORDS_GETTER("order.field.statusName"));
	// 货主简称
	DTO_FIELD(String, shipperShortName);
	// 调度员姓名
	DTO_FIELD(String, dispatcherName);
	// 装货时间
	API_DTO_FIELD_DEFAULT(String, loadTime, ZH_WORDS_GETTER("order.field.loadTime"));
	// 卸货时间
	API_DTO_FIELD_DEFAULT(String, unloadTime, ZH_WORDS_GETTER("order.field.unloadTime"));
	// 可用操作（复制/编辑/分配）
};

/**
  * 订单分页传输对象
 */
/**
 * 新增订单的响应数据（orderId + orderNo）
 */
class OrderIdentityDTO : public oatpp::DTO
{
	DTO_INIT(OrderIdentityDTO, DTO);
	DTO_FIELD(Int64, orderId);
	DTO_FIELD(String, orderNo);
};
class OrderPageDTO : public PageDTO<OrderListDTO::Wrapper>
{
	DTO_INIT(OrderPageDTO, PageDTO<OrderListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_ORDER_DTO_
