package com.zeroone.star.project.query.j3.contracttype;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;

/**
 * <p>
 * 描述：ContractType查询对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "ContractType查询对象")
public class ContractTypeQuery extends PageQuery {

    @Schema(description = "关键字（名称/编号/创建人，模糊匹配）", example = "运输")
    private String keyword;

    @Schema(description = "创建时间起（yyyy-MM-dd）", example = "2026-03-28")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private LocalDate createTimeBegin;

    @Schema(description = "创建时间止（yyyy-MM-dd）", example = "2026-03-30")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private LocalDate createTimeEnd;

    @Schema(description = "合同模板类型筛选（1委托运输协议 5公路运输合同 10集装箱运输合同）", example = "10", allowableValues = {"1", "5", "10"})
    private Integer templateType;
}
