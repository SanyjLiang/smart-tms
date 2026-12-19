package com.zeroone.star.project.vo.j7.maintain;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelProperty;
import org.apache.fesod.sheet.annotation.format.DateTimeFormat;
import org.apache.fesod.sheet.annotation.write.style.ColumnWidth;
import org.apache.fesod.sheet.annotation.write.style.ContentRowHeight;
import org.apache.fesod.sheet.annotation.write.style.HeadRowHeight;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：保险列表 Excel 导出对象
 * </p>
 * <p>列顺序与原型导出的 12 列保持一致</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author yuji
 * @version 1.0.0
 */
@Data
@HeadRowHeight(30)
@ContentRowHeight(20)
@Schema(description = "保险列表导出数据")
public class InsuranceExportVO {

    @ExcelProperty(value = "保单号", index = 0)
    @ColumnWidth(22)
    @Schema(description = "保单号", example = "76124s2215691")
    private String policyNumber;

    @ExcelProperty(value = "保险类型", index = 1)
    @ColumnWidth(12)
    @Schema(description = "保险类型名称", example = "商业险")
    private String insuranceTypeName;

    @ExcelProperty(value = "保险金额", index = 2)
    @ColumnWidth(14)
    @Schema(description = "保险金额", example = "1000.00")
    private BigDecimal insuranceAmount;

    @ExcelProperty(value = "保险单费用", index = 3)
    @ColumnWidth(16)
    @Schema(description = "保险单费用", example = "500.00")
    private BigDecimal policyInsuranceAmount;

    @ExcelProperty(value = "投保时间", index = 4)
    @ColumnWidth(14)
    @Schema(description = "投保时间", example = "2026-01-01")
    @DateTimeFormat("yyyy-MM-dd")
    private LocalDate effectDate;

    @ExcelProperty(value = "有效期至", index = 5)
    @ColumnWidth(14)
    @Schema(description = "有效期至", example = "2026-12-31")
    @DateTimeFormat("yyyy-MM-dd")
    private LocalDate expireDate;

    @ExcelProperty(value = "登记日期", index = 6)
    @ColumnWidth(14)
    @Schema(description = "登记日期", example = "2026-01-01")
    @DateTimeFormat("yyyy-MM-dd")
    private LocalDate enrollDate;

    @ExcelProperty(value = "备注", index = 7)
    @ColumnWidth(24)
    @Schema(description = "备注", example = "年度商业险")
    private String remark;

    @ExcelProperty(value = "保险公司", index = 8)
    @ColumnWidth(32)
    @Schema(description = "保险公司名称", example = "中国人民财产保险股份有限公司")
    private String insuranceCompanyName;

    @ExcelProperty(value = "保险对象", index = 9)
    @ColumnWidth(18)
    @Schema(description = "保险对象名称（车牌号或托架号）", example = "豫C8763S")
    private String moduleName;

    @ExcelProperty(value = "创建人", index = 10)
    @ColumnWidth(12)
    @Schema(description = "创建人姓名", example = "管理员")
    private String createUserName;

    @ExcelProperty(value = "创建时间", index = 11)
    @ColumnWidth(22)
    @Schema(description = "创建时间", example = "2026-03-28 01:48:45")
    @DateTimeFormat("yyyy-MM-dd")
    private LocalDateTime createTime;
}
