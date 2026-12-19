package com.zeroone.star.project.dto.j2.syslog;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.io.Serializable;

/**
 * <p>
 * 描述：单据日志写入数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 王亮
 * @version 1.0.0
 */
@Schema(description = "单据日志写入数据对象")
@Data
public class DataTracerDTO implements Serializable {
    /**
     * 单据ID
     */
    @Schema(description = "单据ID，字符串传输，兼容数据库无符号bigint（最大20位）",
            example = "18446744073709551615", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "单据ID不能为空")
    private String businessId;

    /**
     * 单据类型
     */
    @Schema(description = "单据类型", example = "6", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "单据类型不能为空")
    private Integer businessType;

    /**
     * 单据类型对应的中文
     */
    @Schema(description = "单据类型对应的中文", example = "运单", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "单据类型名称不能为空")
    private String businessTypeDesc;

    /**
     * 操作类型
     */
    @Schema(description = "操作类型 1保存 2更新 3删除 4审核", example = "2", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "操作类型不能为空")
    private Integer operateType;

    /**
     * 操作类型对应的中文
     */
    @Schema(description = "操作类型对应的中文", example = "更新", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "操作类型名称不能为空")
    private String operateTypeDesc;

    /**
     * 操作内容
     */
    @Schema(description = "操作内容", example = "修改运单预计到货时间")
    private String operateContent;

    /**
     * 变更差异
     */
    @Schema(description = "变更差异，统一 diff 文本，前端用 diff2html 渲染")
    private String diff;

    /**
     * 操作人ID
     */
    @Schema(description = "操作人ID，服务端从凭证注入时可不传", example = "1001")
    private Long operatorId;

    /**
     * 操作人名称
     */
    @Schema(description = "操作人名称，服务端从凭证注入时可不传", example = "王志强")
    private String operatorName;

    /**
     * 操作人类型
     */
    @Schema(description = "操作人类型 1员工 2司机 3货主 4系统", example = "1")
    private Integer operatorType;

    /**
     * 操作人类型描述
     */
    @Schema(description = "操作人类型描述", example = "员工")
    private String operatorTypeDesc;

    /**
     * 额外信息
     */
    @Schema(description = "额外信息，JSON 串，含变更前/后对象与 objectClass", example = "{\"waybill_no\":\"WB20261014008\"}")
    private String extraData;

    /**
     * 操作IP
     */
    @Schema(description = "操作IP，服务端注入时可不传", example = "192.168.1.101")
    private String ip;

    /**
     * 浏览器标识
     */
    @Schema(description = "浏览器标识，服务端注入时可不传", example = "Mozilla/5.0 (Windows NT 10.0; Win64; x64)")
    private String userAgent;
}
