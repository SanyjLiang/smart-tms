package com.zeroone.star.project.dto.j2.sm.dd;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * <p>
 * 描述：新增字典类型参数
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 世界
 * @version 1.0.0
 */
@Data
@Schema(description = "新增字典类型参数")
public class DictTypeAddDTO {

    @NotBlank(message = "字典类型名称不能为空")
    @Size(max = 50, message = "字典类型名称不能超过50个字符")
    @Schema(description = "字典类型名称，不要求唯一", example = "车辆类型", requiredMode = Schema.RequiredMode.REQUIRED)
    private String keyName;

    @NotBlank(message = "字典类型编码不能为空")
    @Size(max = 50, message = "字典类型编码不能超过50个字符")
    @Schema(description = "字典类型编码，在未删除类型中唯一，新增后不可修改", example = "vehicle_type", requiredMode = Schema.RequiredMode.REQUIRED)
    private String keyCode;

    @Size(max = 500, message = "备注不能超过500个字符")
    @Schema(description = "备注，可选，空白内容按null处理", example = "车辆类型分类")
    private String remark;

    public void setKeyName(String keyName) {
        this.keyName = keyName == null ? null : keyName.trim();
    }

    public void setKeyCode(String keyCode) {
        this.keyCode = keyCode == null ? null : keyCode.trim();
    }

    public void setRemark(String remark) {
        this.remark = remark == null ? null : remark.trim();
    }

}
