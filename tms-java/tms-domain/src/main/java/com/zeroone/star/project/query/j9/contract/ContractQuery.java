package com.zeroone.star.project.query.j9.contract;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;
import java.util.List;

/**
 * 合同列表查询条件。
 *
 * @author L
 */
@Data
@Schema(description = "合同列表查询条件")
public class ContractQuery extends PageQuery {

    @Schema(description = "企业ID，由后端从登录上下文注入，前端无需传递", hidden = true)
    private Long enterpriseId;

    @Schema(description = "查询关键字，模糊匹配合同编号、合同名称或关联订单号；为空或不传时不按关键字筛选", example = "合约")
    private String keywords = "";

    @Min(value = 0, message = "合同状态只能为0、1或2")
    @Max(value = 2, message = "合同状态只能为0、1或2")
    @Schema(description = "合同状态：0待签署、1已签署、2已作废；为null或不传时不按状态筛选", example = "1", allowableValues = {"0", "1", "2"})
    private Integer status;

    @Schema(description = "合同类型ID，对应合同类型下拉选项的值；为null或不传时不按合同类型筛选", example = "1")
    private Integer contractType;

    @Schema(description = "合同创建时间范围，第1项为开始时间，第2项为结束时间；空数组、null或不传时不按创建时间筛选", example = "[\"2026-11-01\", \"2026-11-22\"]")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private List<LocalDate> createTime;

}