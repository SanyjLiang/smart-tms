package com.zeroone.star.project.query.j9.order;

import com.fasterxml.jackson.annotation.JsonIgnore;
import jakarta.validation.constraints.AssertTrue;
import com.zeroone.star.project.support.j9.order.IntegerValues;
import com.fasterxml.jackson.annotation.JsonAlias;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import java.time.LocalDate;
import java.util.List;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * 订单分页查询条件。
 *
 * @author j9
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "订单分页查询条件")
public class OrderPageQuery extends PageQuery {

    /** 初始化订单查询默认分页参数。 */
    public OrderPageQuery() {
        setPageIndex(1);
        setPageSize(10);
    }

    /**
     * 获取查询页码。
     *
     * @return 当前页码，默认1
     */
    @Override
    @Schema(description = "查询页码；兼容前端请求字段pageNum，两者只需提交一个", example = "1", defaultValue = "1", minimum = "1")
    public long getPageIndex() {
        return super.getPageIndex();
    }

    /**
     * 接收查询页码，兼容参考前端的pageNum字段。
     *
     * @param pageIndex 查询页码
     */
    @Override
    @JsonAlias("pageNum")
    public void setPageIndex(long pageIndex) {
        super.setPageIndex(pageIndex);
    }

    /**
     * 获取每页条数。
     *
     * @return 每页条数，默认10
     */
    @Override
    @Schema(description = "查询条数", example = "10", defaultValue = "10", minimum = "1")
    public long getPageSize() {
        return super.getPageSize();
    }

    /** 关键字：订单号、创建人、货物名称。 */
    @Schema(description = "关键字：订单号、创建人、货物名称", example = "木材")
    @Size(max = 200)
    private String keywords;

    /** 客户联系人筛选条件。 */
    @Schema(description = "客户联系人", example = "李四")
    @Size(max = 100)
    private String shipperContact;

    /** 货主ID。 */
    @Schema(description = "货主ID", example = "1001")
    @Positive
    private Long shipperId;

    /** 调度员ID。 */
    @Schema(description = "调度员ID", example = "1001")
    @Positive
    private Long scheduleId;

    /** 销售人员ID列表。 */
    @Schema(description = "销售人员ID列表", example = "[1001, 1002]")
    private List<@Positive(message = "销售人员ID必须大于0") Long> managerIdList;

    /** 货物类型字典编码。 */
    @Schema(description = "货物类型字典编码", example = "0100")
    @Size(max = 100)
    private String cargoTypeClassificationCode;

    /** 订单编号。 */
    @Schema(description = "订单编号", example = "TDD202611200001")
    @Size(max = 200)
    private String orderNo;

    /** 货主全称。 */
    @Schema(description = "货主全称", example = "易运科技有限公司")
    @Size(max = 200)
    private String consignor;

    /** 货主简称。 */
    @Schema(description = "货主简称", example = "易运科技")
    @Size(max = 200)
    private String shortName;

    /** 提箱地点。 */
    @Schema(description = "提箱地点", example = "郑州陆港")
    @Size(max = 200)
    private String containerLocation;

    /** 装货地点。 */
    @Schema(description = "装货地点", example = "郑州仓库")
    @Size(max = 200)
    private String placingLocation;

    /** 卸货地点。 */
    @Schema(description = "卸货地点", example = "西安仓库")
    @Size(max = 200)
    private String unloadingLocation;

    /** 还箱地点。 */
    @Schema(description = "还箱地点", example = "西安陆港")
    @Size(max = 200)
    private String returnContainerLocation;

    /** 创建人。 */
    @Schema(description = "创建人", example = "张三")
    @Size(max = 200)
    private String createUserName;

    /** 运输类型：1002998-集装箱运输，1002996-普货运输。 */
    @Schema(description = "运输类型：1002998-集装箱运输，1002996-普货运输", example = "1002998", type = "integer", allowableValues = {"1002998", "1002996"})
    @IntegerValues(value = {1002998, 1002996}, message = "businessTypeCode取值不合法")
    private Integer businessTypeCode;

    /** 订单类型：1-普通订单，2-网络货运。 */
    @Schema(description = "订单类型：1-普通订单，2-网络货运", example = "1", type = "integer", allowableValues = {"1", "2"})
    @IntegerValues(value = {1, 2}, message = "orderType取值不合法")
    private Integer orderType;

    /** 订单状态：50-运输中，60-已完成，70-已取消；不传表示全部。 */
    @Schema(description = "订单状态：50-运输中，60-已完成，70-已取消；不传表示全部", example = "50", type = "integer", allowableValues = {"50", "60", "70"})
    @IntegerValues(value = {50, 60, 70}, message = "status取值不合法")
    private Integer status;

    /** 所属区域编码。 */
    @Schema(description = "所属区域编码", example = "AREA_001")
    @Size(max = 100)
    private String areaId;

    /** 业务类型ID。 */
    @Schema(description = "业务类型ID", example = "1003")
    @Positive
    private Long containerBusinessTypeId;

    /** 柜型ID。 */
    @Schema(description = "柜型ID", example = "1004")
    @Positive
    private Long cabinetId;

    /** 是否分段运输。 */
    @Schema(description = "是否分段运输", example = "false")
    private Boolean splitTransportFlag;

    /** 是否已分配运单。 */
    @Schema(description = "是否已分配运单", example = "false")
    private Boolean scheduleFlag;

    /** 是否隐藏取消订单，与前端默认行为一致。 */
    @Schema(description = "是否隐藏取消订单，默认true", example = "true", defaultValue = "true")
    private Boolean hideCancelFlag = true;

    /** 创建日期开始（含）。 */
    @Schema(description = "创建日期开始（含）", example = "2026-11-20")
    private LocalDate startTime;

    /** 创建日期结束（含）。 */
    @Schema(description = "创建日期结束（含）", example = "2026-11-20")
    private LocalDate endTime;

    /** 最迟提箱日期开始（含）。 */
    @Schema(description = "最迟提箱日期开始（含）", example = "2026-11-20")
    private LocalDate latestPackingTimeStart;

    /** 最迟提箱日期结束（含）。 */
    @Schema(description = "最迟提箱日期结束（含）", example = "2026-11-20")
    private LocalDate latestPackingTimeEnd;

    /** 装货日期开始（含）。 */
    @Schema(description = "装货日期开始（含）", example = "2026-11-20")
    private LocalDate startLoadTime;

    /** 装货日期结束（含）。 */
    @Schema(description = "装货日期结束（含）", example = "2026-11-20")
    private LocalDate endLoadTime;

    /** 卸货日期开始（含）。 */
    @Schema(description = "卸货日期开始（含）", example = "2026-11-20")
    private LocalDate startUnloadTime;

    /** 卸货日期结束（含）。 */
    @Schema(description = "卸货日期结束（含）", example = "2026-11-20")
    private LocalDate endUnloadTime;

    /** 创建日期开始不能晚于结束。 */
    @JsonIgnore
    @Schema(hidden = true)
    @AssertTrue(message = "创建日期开始不能晚于结束")
    public boolean isCreationDatesOrdered() {
        return startTime == null || endTime == null || !startTime.isAfter(endTime);
    }

    /** 最迟提箱日期开始不能晚于结束。 */
    @JsonIgnore
    @Schema(hidden = true)
    @AssertTrue(message = "最迟提箱日期开始不能晚于结束")
    public boolean isPackingDatesOrdered() {
        return latestPackingTimeStart == null || latestPackingTimeEnd == null || !latestPackingTimeStart.isAfter(latestPackingTimeEnd);
    }

    /** 装货日期开始不能晚于结束。 */
    @JsonIgnore
    @Schema(hidden = true)
    @AssertTrue(message = "装货日期开始不能晚于结束")
    public boolean isLoadingDatesOrdered() {
        return startLoadTime == null || endLoadTime == null || !startLoadTime.isAfter(endLoadTime);
    }

    /** 卸货日期开始不能晚于结束。 */
    @JsonIgnore
    @Schema(hidden = true)
    @AssertTrue(message = "卸货日期开始不能晚于结束")
    public boolean isUnloadingDatesOrdered() {
        return startUnloadTime == null || endUnloadTime == null || !startUnloadTime.isAfter(endUnloadTime);
    }
}
