package com.zeroone.star.project.vo.j10.statistics;

import com.zeroone.star.project.vo.j10.common.BaseExportVO;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelProperty;

import java.math.BigDecimal;

/**
 * <p>描述：客服日报导出结果（Excel 列定义）</p>
 * <p>列顺序与原型客服日报表格一致，供 fesod-sheet 导出使用；列宽、表头与内容样式继承 BaseExportVO。</p>
 *
 * @author xiaoyang
 * @version 1.0.0
 */
@Data
@Schema(description = "客服日报导出结果")
public class CustomerServiceDayStatisticExportVO extends BaseExportVO {

    @ExcelProperty("序号")
    @Schema(description = "序号", example = "1")
    private String serialNo;

    @ExcelProperty("员工")
    private String employeeName;

    @ExcelProperty("所属部门")
    private String departmentName;

    @ExcelProperty("业务所属公司")
    private String enterpriseName;

    @ExcelProperty("订单量")
    private Integer orderCount;

    @ExcelProperty("运单量")
    private Integer waybillCount;

    @ExcelProperty("运单金额-应收")
    private BigDecimal totalReceiveAmount;

    @ExcelProperty("运单金额-应付")
    private BigDecimal totalPayableAmount;

    @ExcelProperty("异常订单量")
    private Integer cancelOrderCount;

    @ExcelProperty("提交应付单量")
    private Integer payOrderCount;

    @ExcelProperty("应付金额")
    private BigDecimal payableAmount;

    @ExcelProperty("去年同期运单量")
    private Integer lastYearWaybillCount;

    @ExcelProperty("同期运单金额")
    private BigDecimal lastYearWaybillAmount;

    @ExcelProperty("比例")
    private String rateText;
}
