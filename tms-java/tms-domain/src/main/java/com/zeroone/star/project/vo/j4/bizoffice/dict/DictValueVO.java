package com.zeroone.star.project.vo.j4.bizoffice.dict;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 描述：字典值显示对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author BMXB
 * @version 1.0.0
 */
@Data
@Schema(description = "字典值显示对象")
public class DictValueVO {

    @Schema(description = "字典值ID", example = "259")
    private Long dictValueId;

    @Schema(description = "字典分类ID", example = "114")
    private Long dictKeyId;

    @Schema(description = "字典值编码", example = "1")
    private String valueCode;

    @Schema(description = "字典值名称", example = "运单审批")
    private String valueName;

    @Schema(description = "排序", example = "0")
    private Integer sort;

    @Schema(description = "备注", example = "审批流程类型")
    private String remark;
}
