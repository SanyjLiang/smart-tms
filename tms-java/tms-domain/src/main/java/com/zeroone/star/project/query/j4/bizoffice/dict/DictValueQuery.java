package com.zeroone.star.project.query.j4.bizoffice.dict;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

/**
 * <p>
 * 描述：字典值查询条件对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author BMXB
 * @version 1.0.0
 */
@Data
@Schema(description = "查询字典值信息")
public class DictValueQuery {

    @Schema(description = "字典分类ID", example = "114", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "字典分类ID不能为空")
    private Long dictKeyId;

    @Schema(description = "搜索词，匹配字典值编码或名称", example = "审批")
    private String searchWord;

    @Schema(description = "查询页码", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "页码不能为空")
    @Min(value = 1, message = "页码最小值为1")
    private Integer pageNum;

    @Schema(description = "每页条数", example = "10", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "每页条数不能为空")
    @Min(value = 1, message = "每页条数最小值为1")
    @Max(value = 500, message = "每页条数最大为500")
    private Integer pageSize;

    @Schema(description = "删除标识", hidden = true)
    private Boolean deletedFlag;
}
