package com.zeroone.star.project.vo.j10.operation;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelIgnoreUnannotated;
import org.apache.fesod.sheet.annotation.ExcelProperty;

import java.util.List;

/**
 * 车辆运单统计VO
 */
@Data
@Schema(description = "车辆运单统计VO")
public class VehicleWaybillStatisticsVO {

    @Schema(description = "车辆ID", example = "1")
    private Long vehicleId;

    @Schema(description = "车牌号", example = "豫CD8881")
    private String vehicleNumber;

    @Schema(description = "运单数量", example = "20")
    private Integer waybillAmount;

    @Schema(description = "司机姓名", examples = {"张三", "李四", "王五", "..."})
    private List<String> driverNameList;

    @Schema(description = "排行", example = "1")
    private Integer rank;
}
