package com.zeroone.star.project.vo.j10.operation;

import com.zeroone.star.project.vo.j10.common.BaseExportVO;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelIgnoreUnannotated;
import org.apache.fesod.sheet.annotation.ExcelProperty;
import org.apache.fesod.sheet.annotation.write.style.ColumnWidth;
import org.apache.fesod.sheet.annotation.write.style.ContentStyle;
import org.apache.fesod.sheet.annotation.write.style.HeadFontStyle;
import org.apache.fesod.sheet.annotation.write.style.HeadStyle;
import org.apache.fesod.sheet.enums.BooleanEnum;
import org.apache.fesod.sheet.enums.poi.HorizontalAlignmentEnum;
import org.apache.fesod.sheet.enums.poi.VerticalAlignmentEnum;
import org.apache.poi.ss.usermodel.HorizontalAlignment;
import org.apache.poi.ss.usermodel.VerticalAlignment;

import java.math.BigDecimal;

/**
 * 外调车油卡比例导出VO
 */
@Data
@Schema(description = "外调车油卡比例导出VO")
public class OilCardRateExportVO extends BaseExportVO {

    @Schema(description = "员工姓名", example = "张三")
    @ExcelProperty(value = "员工姓名", index = 0)
    private String employeeName;

    @Schema(description = "应付金额", example = "1000.00")
    @ExcelProperty(value = "外调车运费成本", index = 1)
    private BigDecimal payableAmount;

    @Schema(description = "油卡金额", example = "800.00")
    @ExcelProperty(value = "分配外调车油卡", index = 2)
    private BigDecimal oilCardAmount;

    @Schema(description = "油卡比例", example = "80")
    @ExcelProperty(value = "油卡比例", index = 3)
    private String oilCardRate;
}
