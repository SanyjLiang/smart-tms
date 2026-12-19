package com.zeroone.star.project.query.j2.sm.em;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * 企业分页查询对象，列表查询条件
 */
@Schema(description = "企业查询条件对象")
@EqualsAndHashCode(callSuper = true)
@Data
public class EnterpriseQuery extends PageQuery {
    /**
     * 企业名称，模糊查询
     */
    @Schema(description = "企业名称，模糊查询",example = "零一科技")
    private String enterpriseName;

    /**
     * 联系人，模糊查询
     */
    @Schema(description = "联系人",example = "赵敏")
    private String contact;

    /**
     * 企业类型，精确查询
     */
    @Schema(description = "企业类型 1非网络货运平台企业 2网络货运平台企业",example = "1")
    @Min(value = 1, message = "企业类型只能为1或2")
    @Max(value = 2, message = "企业类型只能为1或2")
    private Integer type;

    /**
     * 禁用状态，正常状态为0，禁用状态为1
     */
    @Schema(description = "禁用状态，正常状态为0，禁用状态为1",example = "1")
    @Min(value = 0, message = "企业禁用状态只能为0或1")
    @Max(value = 1, message = "企业禁用状态只能为0或1")
    private Integer disabledFlag;


}
