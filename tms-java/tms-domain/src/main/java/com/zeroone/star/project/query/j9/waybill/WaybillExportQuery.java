package com.zeroone.star.project.query.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.AssertTrue;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;
import java.time.temporal.ChronoUnit;
import java.util.List;

/**
 * 导出运单查询条件
 * 根据md文档——与运单列表查询条件保持一致，但导出不分页
 */
@Data
@Schema(description = "导出运单查询条件（与运单列表查询条件一致，不分页）")
public class WaybillExportQuery {

    @Schema(description = "企业id（后端从登录态写入，前端不传）", hidden = true)
    private Long enterpriseId;

    @Schema(description = "关键字：运单号/创建人/订单号/箱号/铅封号", example = "豫A12345")
    private String keywords;

    @Schema(description = "运单号，多个用英文逗号拼接", example = "YD20261101001,YD20261101002")
    private String waybillNumbers;

    @Schema(description = "货主ID", example = "1")
    private Long shipperId;

    @Schema(description = "车辆ID列表", example = "1,2")
    private List<Long> vehicleIdList;

    @Schema(description = "司机ID列表", example = "3,4")
    private List<Long> driverIdList;

    @Schema(description = "销售ID列表", example = "5")
    private List<Long> managerIdList;

    @Schema(description = "调度员ID列表", example = "6")
    private List<Long> scheduleIdList;

    @Schema(description = "客服ID列表", example = "7")
    private List<Long> customerIdList;

    @Schema(description = "车辆经营方式", example = "1")
    private List<Integer> vehicleBusinessMode;

    @Schema(description = "运单异常类型", example = "1")
    private List<Integer> exceptionTypeList;

    @Schema(description = "创建时间-开始（必填）", example = "2026-11-01", requiredMode = Schema.RequiredMode.REQUIRED)
    @DateTimeFormat(iso = DateTimeFormat.ISO.DATE)
    @NotNull(message = "创建时间不能为空")
    private LocalDate createTimeStart;

    @Schema(description = "创建时间-结束（必填）", example = "2026-11-19", requiredMode = Schema.RequiredMode.REQUIRED)
    @DateTimeFormat(iso = DateTimeFormat.ISO.DATE)
    @NotNull(message = "创建时间不能为空")
    private LocalDate createTimeEnd;

    @Schema(description = "是否隐藏作废单据", example = "true")
    private Boolean hideCancelFlag;

    @AssertTrue(message = "创建时间起止范围不能超过100天")
    public boolean isCreateTimeRangeValid() {
        if (createTimeStart == null || createTimeEnd == null) {
            return true;
        }
        return !createTimeEnd.isBefore(createTimeStart)
                && ChronoUnit.DAYS.between(createTimeStart, createTimeEnd) < 100;
    }
}
