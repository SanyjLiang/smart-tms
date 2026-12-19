package com.zeroone.star.project.query.j4.bizoffice.enterprise.invoice;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Size;
import lombok.Data;
import lombok.EqualsAndHashCode;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;

/**
 * 发票信息查询条件
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "发票信息查询条件")
public class InvoiceQuery extends PageQuery {

    @Size(max = 200, message = "关键字最多200个字符")
    @Schema(description = "查询关键字，可匹配开票抬头、银行账户或创建人")
    private String keywords;

    @Schema(description = "查询开始日期", example = "2022-01-01")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private LocalDate startTime;

    @Schema(description = "查询结束日期", example = "2022-12-31")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private LocalDate endTime;

    @Schema(description = "企业ID，只查询该企业的发票；不传按当前登录企业", example = "2",
            type = "integer", format = "int64")
    private Long enterpriseId;
}
