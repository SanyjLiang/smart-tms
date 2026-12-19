package com.zeroone.star.project.vo.j10.operation;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelIgnoreUnannotated;
import org.apache.fesod.sheet.annotation.ExcelProperty;

import java.math.BigDecimal;

/**
 * 外调车油卡比例VO
 */
@Data
@Schema(description = "外调车油卡比例VO")
public class OilCardRateVO {

    @Schema(description = "员工姓名", example = "张三")
    private String employeeName;

    @Schema(description = "应付金额", example = "1000.00")
    private BigDecimal payableAmount;

    @Schema(description = "油卡金额", example = "800.00")
    private BigDecimal oilCardAmount;

    @Schema(description = "油卡比例", example = "80")
    private BigDecimal oilCardRate;
}
