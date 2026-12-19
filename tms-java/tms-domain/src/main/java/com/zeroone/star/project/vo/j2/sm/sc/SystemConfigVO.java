package com.zeroone.star.project.vo.j2.sm.sc;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDateTime;


@Schema(description = "系统参数显示对象")
@Data
public class SystemConfigVO {

    /**
     * 主键：修改、删除时靠它定位具体是哪一条
     */
    @Schema(description = "系统参数唯一编号", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long systemConfigId;

    /**
     * 参数名称
     */
    @Schema(description = "参数名称", example = "万能密码", requiredMode = Schema.RequiredMode.REQUIRED)
    private String configName;

    /**
     * 参数键：业务上唯一，其他模块按它取值
     */
    @Schema(description = "参数键（唯一标识）", example = "super_password", requiredMode = Schema.RequiredMode.REQUIRED)
    private String configKey;

    /**
     * 参数值：库里是 text，可能是纯文本，也可能是一段 JSON
     */
    @Schema(description = "参数值，支持 JSON 或普通文本", example = "789321", requiredMode = Schema.RequiredMode.REQUIRED)
    private String configValue;

    /**
     * 备注
     */
    @Schema(description = "备注", example = "更新人：管理员")
    private String remark;

    /**
     * 创建时间：库里 DEFAULT CURRENT_TIMESTAMP，插入时不用手填
     */
    @Schema(description = "创建时间", example = "2026-11-14 10:24:58", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTime;

    /**
     * 上次修改时间：库里 ON UPDATE CURRENT_TIMESTAMP，更新时自动改
     */
    @Schema(description = "上次修改时间", example = "2026-11-14 10:24:58")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime updateTime;
}
