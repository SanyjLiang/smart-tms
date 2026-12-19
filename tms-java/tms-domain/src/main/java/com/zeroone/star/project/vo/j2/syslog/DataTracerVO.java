package com.zeroone.star.project.vo.j2.syslog;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：单据日志列表显示数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 王亮
 * @version 1.0.0
 */
@Schema(description = "单据日志列表显示对象")
@Data
public class DataTracerVO implements Serializable {
    /**
     * 单据日志主键
     */
    @Schema(description = "单据日志主键", example = "209", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long dataTracerId;

    /**
     * 单据ID
     */
    @Schema(description = "单据ID，字符串返回，避免前端 JS 精度丢失", example = "18446744073709551615",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private String businessId;

    /**
     * 单据类型
     */
    @Schema(description = "单据类型", example = "6", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer businessType;

    /**
     * 单据类型对应的中文
     */
    @Schema(description = "单据类型对应的中文", example = "运单", requiredMode = Schema.RequiredMode.REQUIRED)
    private String businessTypeDesc;

    /**
     * 操作类型
     */
    @Schema(description = "操作类型 1保存 2更新 3删除 4审核", example = "2", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer operateType;

    /**
     * 操作类型对应的中文
     */
    @Schema(description = "操作类型对应的中文", example = "更新", requiredMode = Schema.RequiredMode.REQUIRED)
    private String operateTypeDesc;

    /**
     * 操作内容
     */
    @Schema(description = "操作内容", example = "修改运单预计到货时间")
    private String operateContent;

    /**
     * 操作人ID
     */
    @Schema(description = "操作人ID", example = "1001", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long operatorId;

    /**
     * 操作人名称
     */
    @Schema(description = "操作人名称", example = "王志强", requiredMode = Schema.RequiredMode.REQUIRED)
    private String operatorName;

    /**
     * 操作人类型
     */
    @Schema(description = "操作人类型 1员工 2司机 3货主 4系统", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer operatorType;

    /**
     * 操作人类型描述
     */
    @Schema(description = "操作人类型描述", example = "员工", requiredMode = Schema.RequiredMode.REQUIRED)
    private String operatorTypeDesc;

    /**
     * 操作IP
     */
    @Schema(description = "操作IP", example = "192.168.1.101")
    private String ip;

    /**
     * 操作时间
     */
    @Schema(description = "操作时间", example = "2026-10-14 10:23:41", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTime;
}
