package com.zeroone.star.project.vo.j10.customer_service;

import com.zeroone.star.project.vo.j10.common.BaseExportVO;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelIgnoreUnannotated;
import org.apache.fesod.sheet.annotation.ExcelProperty;
import org.apache.fesod.sheet.annotation.write.style.ColumnWidth;

import java.util.List;

/**
 * 客服运单统计导出VO
 */
@Data
@Schema(description = "客服运单统计导出VO")
public class CustomerWaybillCountExportVO extends BaseExportVO {

    @ExcelProperty(value = "客服姓名", index = 0)
    private String employeeName;

    @ExcelProperty(value = "运输类型", index = 1)
    private String tripType;

    @ExcelProperty(value = "第1天",  index = 2)  private Integer day1;
    @ExcelProperty(value = "第2天",  index = 3)  private Integer day2;
    @ExcelProperty(value = "第3天",  index = 4)  private Integer day3;
    @ExcelProperty(value = "第4天",  index = 5)  private Integer day4;
    @ExcelProperty(value = "第5天",  index = 6)  private Integer day5;
    @ExcelProperty(value = "第6天",  index = 7)  private Integer day6;
    @ExcelProperty(value = "第7天",  index = 8)  private Integer day7;
    @ExcelProperty(value = "第8天",  index = 9)  private Integer day8;
    @ExcelProperty(value = "第9天",  index = 10) private Integer day9;
    @ExcelProperty(value = "第10天", index = 11) private Integer day10;
    @ExcelProperty(value = "第11天", index = 12) private Integer day11;
    @ExcelProperty(value = "第12天", index = 13) private Integer day12;
    @ExcelProperty(value = "第13天", index = 14) private Integer day13;
    @ExcelProperty(value = "第14天", index = 15) private Integer day14;
    @ExcelProperty(value = "第15天", index = 16) private Integer day15;
    @ExcelProperty(value = "第16天", index = 17) private Integer day16;
    @ExcelProperty(value = "第17天", index = 18) private Integer day17;
    @ExcelProperty(value = "第18天", index = 19) private Integer day18;
    @ExcelProperty(value = "第19天", index = 20) private Integer day19;
    @ExcelProperty(value = "第20天", index = 21) private Integer day20;
    @ExcelProperty(value = "第21天", index = 22) private Integer day21;
    @ExcelProperty(value = "第22天", index = 23) private Integer day22;
    @ExcelProperty(value = "第23天", index = 24) private Integer day23;
    @ExcelProperty(value = "第24天", index = 25) private Integer day24;
    @ExcelProperty(value = "第25天", index = 26) private Integer day25;
    @ExcelProperty(value = "第26天", index = 27) private Integer day26;
    @ExcelProperty(value = "第27天", index = 28) private Integer day27;
    @ExcelProperty(value = "第28天", index = 29) private Integer day28;
    @ExcelProperty(value = "第29天", index = 30) private Integer day29 = 0;
    @ExcelProperty(value = "第30天", index = 31) private Integer day30 = 0;
    @ExcelProperty(value = "第31天", index = 32) private Integer day31 = 0;

    @ExcelProperty(value = "合计", index = 33)
    private Integer waybillTotal;
}
