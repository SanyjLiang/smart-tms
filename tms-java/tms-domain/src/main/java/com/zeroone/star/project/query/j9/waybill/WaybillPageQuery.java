package com.zeroone.star.project.query.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import com.fasterxml.jackson.annotation.JsonAlias;
import com.zeroone.star.project.query.PageQuery;
import jakarta.validation.constraints.AssertTrue;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.time.LocalDate;
import java.util.List;

/** 运单列表和费用统计接口共用的筛选条件。字段名对应前端的POST JSON。 */
@Data
@Schema(description = "运单列表查询条件")
public class WaybillPageQuery extends PageQuery {
    /**
     * 初始化分页默认值。
     * 父类 pageIndex/pageSize 是基本类型 long，请求里不传时值为 0，
     * 会被父类 @Min(1) 判成非法参数，所以给一个可用默认值（第 1 页、每页 10 条）。
     */
    public WaybillPageQuery() {
        setPageIndex(1);
        setPageSize(10);
    }


    /**
     * 保持现有前端的pageNum请求字段，并映射到公共分页字段pageIndex。
     */
    @JsonAlias("pageNum")
    public void setPageIndex(long pageIndex) {
        super.setPageIndex(pageIndex);
    }

    @Schema(description = "多个运单号，前端以逗号分隔")
    private String waybillNumbers;

    @Schema(description = "关键字：运单号/创建人/订单号/箱号/铅封号")
    @Size(max = 200, message = "关键字长度不能超过200")
    private String keywords;

    @Schema(description = "销售人员ID列表")
    @Size(max = 100, message = "销售人员ID不能超过100个")
    private List<@Positive(message = "销售人员ID必须大于0") Long> managerIdList;

    @Schema(description = "调度人员ID列表")
    @Size(max = 100, message = "调度人员ID不能超过100个")
    private List<@Positive(message = "调度人员ID必须大于0") Long> scheduleIdList;

    @Schema(description = "客服人员ID列表")
    @Size(max = 100, message = "客服人员ID不能超过100个")
    private List<@Positive(message = "客服人员ID必须大于0") Long> customerIdList;

    @Schema(description = "货主ID")
    @Positive(message = "货主ID必须大于0")
    private Long shipperId;

    @Schema(description = "车辆ID列表")
    @Size(max = 100, message = "车辆ID不能超过100个")
    private List<@Positive(message = "车辆ID必须大于0") Long> vehicleIdList;

    @Schema(description = "司机ID列表")
    @Size(max = 100, message = "司机ID不能超过100个")
    private List<@Positive(message = "司机ID必须大于0") Long> driverIdList;

    @Schema(description = "车队ID")
    @Positive(message = "车队ID必须大于0")
    private Long fleetId;

    @Schema(description = "企业ID列表")
    @Size(max = 100, message = "企业ID不能超过100个")
    private List<@Positive(message = "企业ID必须大于0") Long> enterpriseIdList;

    @Schema(description = "运单状态编码列表")
    private List<Integer> waybillStatusList;

    @Schema(description = "Tab传入的单个运单状态编码")
    private Integer waybillStatus;

    @Schema(description = "付款状态编码")
    private Integer payStatus;

    @Schema(description = "审核状态编码")
    private Integer auditStatus;

    @Schema(description = "是否隐藏作废运单")
    private Boolean hideCancelFlag;

    @Schema(description = "异常类型编码列表")
    private List<Integer> exceptionTypeList;

    @Schema(description = "车辆经营方式编码列表")
    private List<Integer> vehicleBusinessMode;

    @Schema(description = "订单类型编码")
    private Integer orderType;

    @Schema(description = "结算类型编码")
    private Integer settleType;

    @Schema(description = "结算方式编码")
    private Integer settleMode;

    @Schema(description = "运输方式编码")
    private Integer transportMode;

    @Schema(description = "是否提交过收款")
    private Boolean submitReceiveFlag;

    @Schema(description = "创建人角色ID")
    @Positive(message = "创建人角色ID必须大于0")
    private Long createUserRoleId;

    @Schema(description = "是否分段运输")
    private Boolean splitTransportFlag;

    @Schema(description = "运单号")
    @Size(max = 100, message = "运单号长度不能超过100")
    private String waybillNumber;

    @Schema(description = "订单号")
    @Size(max = 100, message = "订单号长度不能超过100")
    private String orderNo;

    @Schema(description = "货主订单号")
    @Size(max = 100, message = "货主订单号长度不能超过100")
    private String shipperOrderNumber;

    @Schema(description = "箱号")
    @Size(max = 1000, message = "箱号长度不能超过1000")
    private String containerNumber;

    @Schema(description = "铅封号")
    @Size(max = 1000, message = "铅封号长度不能超过1000")
    private String leadSealNumber;

    @Schema(description = "柜型ID")
    @Positive(message = "柜型ID必须大于0")
    private Long cabinetId;

    @Schema(description = "运单创建时间开始日期")
    private LocalDate startTime;

    @Schema(description = "运单创建时间结束日期")
    private LocalDate endTime;

    @Schema(description = "业务日期开始")
    private LocalDate businessStartDate;

    @Schema(description = "业务日期结束")
    private LocalDate businessEndDate;

    @Schema(description = "装货开始时间")
    private LocalDate startLoadTime;

    @Schema(description = "装货结束时间")
    private LocalDate endLoadTime;

    @Schema(description = "卸货开始时间")
    private LocalDate startUnloadTime;

    @Schema(description = "卸货结束时间")
    private LocalDate endUnloadTime;

    @Schema(description = "交货开始时间")
    private LocalDate deliverGoodsStartTime;

    @Schema(description = "交货结束时间")
    private LocalDate deliverGoodsEndTime;

    @Schema(description = "最近装箱开始时间")
    private LocalDate latestPackingTimeStart;

    @Schema(description = "最近装箱结束时间")
    private LocalDate latestPackingTimeEnd;

    @Schema(description = "收货开始时间")
    private LocalDate receiveGoodsTimeStart;

    @Schema(description = "收货结束时间")
    private LocalDate receiveGoodsTimeEnd;

    @Schema(description = "提箱地点")
    @Size(max = 100, message = "提箱地点长度不能超过100")
    private String containerLocation;

    @Schema(description = "装货地点")
    @Size(max = 100, message = "装货地点长度不能超过100")
    private String placingLocation;

    @Schema(description = "卸货地点")
    @Size(max = 100, message = "卸货地点长度不能超过100")
    private String unloadingLocation;

    @Schema(description = "还箱地点")
    @Size(max = 100, message = "还箱地点长度不能超过100")
    private String returnContainerLocation;

    @AssertTrue(message = "运单创建时间开始日期不能晚于结束日期")
    public boolean isCreateTimeRangeValid() {
        return isDateRangeValid(startTime, endTime);
    }

    @AssertTrue(message = "业务日期开始时间不能晚于结束时间")
    public boolean isBusinessDateRangeValid() {
        return isDateRangeValid(businessStartDate, businessEndDate);
    }

    @AssertTrue(message = "装货时间开始日期不能晚于结束日期")
    public boolean isLoadTimeRangeValid() {
        return isDateRangeValid(startLoadTime, endLoadTime);
    }

    @AssertTrue(message = "卸货时间开始日期不能晚于结束日期")
    public boolean isUnloadTimeRangeValid() {
        return isDateRangeValid(startUnloadTime, endUnloadTime);
    }

    @AssertTrue(message = "交货时间开始日期不能晚于结束日期")
    public boolean isDeliverGoodsTimeRangeValid() {
        return isDateRangeValid(deliverGoodsStartTime, deliverGoodsEndTime);
    }

    @AssertTrue(message = "最近装箱时间开始日期不能晚于结束日期")
    public boolean isLatestPackingTimeRangeValid() {
        return isDateRangeValid(latestPackingTimeStart, latestPackingTimeEnd);
    }

    @AssertTrue(message = "收货时间开始日期不能晚于结束日期")
    public boolean isReceiveGoodsTimeRangeValid() {
        return isDateRangeValid(receiveGoodsTimeStart, receiveGoodsTimeEnd);
    }

    private boolean isDateRangeValid(LocalDate start, LocalDate end) {
        return start == null || end == null || !end.isBefore(start);
    }
}
