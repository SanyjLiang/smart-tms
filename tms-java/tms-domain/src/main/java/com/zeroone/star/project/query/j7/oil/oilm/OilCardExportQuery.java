package com.zeroone.star.project.query.j7.oil.oilm;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;
import java.util.List;

@Data
@Schema(description = "油卡导出筛选条件")
public class OilCardExportQuery {

    @Size(max = 100)
    @Schema(description = "油卡卡号或创建人关键字")
    private String keyWords;

    @Schema(description = "油卡类型，1 主卡，2 副卡")
    private Integer type;

    @Schema(description = "燃料类型，1 专卡，2 普卡")
    private Integer fuelType;

    @Positive
    @Schema(description = "所属主卡 ID")
    private Long masterOilCardId;

    @Schema(description = "公司 ID 列表")
    private List<@Positive Long> enterpriseIdList;

    @Positive
    @Schema(description = "持卡司机 ID")
    private Long useDriverId;

    @Positive
    @Schema(description = "持卡车辆 ID")
    private Long useVehicleId;

    @Schema(description = "是否禁用")
    private Boolean disabledFlag;

    @DateTimeFormat(iso = DateTimeFormat.ISO.DATE)
    @Schema(description = "创建日期起点", example = "2026-11-01")
    private LocalDate startTime;

    @DateTimeFormat(iso = DateTimeFormat.ISO.DATE)
    @Schema(description = "创建日期终点，包含该日", example = "2026-11-20")
    private LocalDate endTime;

    @DateTimeFormat(iso = DateTimeFormat.ISO.DATE)
    @Schema(description = "金额变动统计起始日期", example = "2026-11-01")
    private LocalDate balanceRecordStartTime;

    @DateTimeFormat(iso = DateTimeFormat.ISO.DATE)
    @Schema(description = "金额变动统计终止日期，包含该日", example = "2026-11-20")
    private LocalDate balanceRecordEndTime;
}
