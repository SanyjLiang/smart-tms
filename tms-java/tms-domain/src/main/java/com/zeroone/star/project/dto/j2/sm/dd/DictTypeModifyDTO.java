package com.zeroone.star.project.dto.j2.sm.dd;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * <p>
 * 描述：修改字典类型参数
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 世界
 * @version 1.0.0
 */
@Data
@Schema(description = "修改字典类型参数，仅修改名称和备注，保留原编码及所属字典项")
public class DictTypeModifyDTO {

    @NotNull(message = "字典类型ID不能为空")
    @Positive(message = "字典类型ID必须大于0")
    @Schema(description = "字典类型ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long dictKeyId;

    @NotBlank(message = "字典类型名称不能为空")
    @Size(max = 50, message = "字典类型名称不能超过50个字符")
    @Schema(description = "字典类型名称，不要求唯一", example = "运输车辆类型", requiredMode = Schema.RequiredMode.REQUIRED)
    private String keyName;

    @Size(max = 500, message = "备注不能超过500个字符")
    @Schema(description = "备注，可选，空白内容按null处理", example = "运输业务使用的车辆分类")
    private String remark;

    public void setKeyName(String keyName) {
        this.keyName = keyName == null ? null : keyName.trim();
    }

    public void setRemark(String remark) {
        this.remark = remark == null ? null : remark.trim();
    }

}
