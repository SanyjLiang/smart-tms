package com.zeroone.star.project.vo.j10.operation;

import com.zeroone.star.project.vo.j10.common.BaseExportVO;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelIgnoreUnannotated;
import org.apache.fesod.sheet.annotation.ExcelProperty;

import java.util.List;

/**
 * 车辆运单统计导出VO
 */
@Data
@Schema(description = "车辆运单统计导出VO")
@ExcelIgnoreUnannotated
public class VehicleWaybillStatisticsExportVO extends BaseExportVO {

    @Schema(description = "车牌号", example = "豫CD8881")
    @ExcelProperty(value = "车牌号", index = 0)
    private String vehicleNumber;

    @Schema(description = "运单数量", example = "20")
    @ExcelProperty(value = "运单数量", index = 1)
    private Integer waybillAmount;

    @Schema(description = "司机姓名", example = "张三,李四,王五")
    @ExcelProperty(value = "司机姓名", index = 2)
    private String driverNameList;

    @Schema(description = "排行", example = "1")
    @ExcelProperty(value = "排行", index = 3)
    private Integer rank;
}
