package com.zeroone.star.project.dto.j4.bizoffice.log;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;
import org.hibernate.validator.constraints.Range;

import java.io.Serializable;

/**
 * <p>
 * 描述：新增操作日志数据传输对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author ZhangZikun6666
 * @version 1.0.0
 */
@Schema(description = "新增操作日志数据传输对象")
@Data
public class OperatorLogAddDTO implements Serializable {
    /**
     * 操作人ID
     */
    @Schema(description = "操作人ID", example = "1002", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "操作人ID不能为空")
    private Long operateUserId;

    /**
     * 操作人名称
     */
    @Schema(description = "操作人名称", example = "李敏", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "操作人名称不能为空")
    @Size(max = 50, message = "操作人名称长度不能超过50")
    private String operateUserName;

    /**
     * 企业ID
     */
    @Schema(description = "企业ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "企业ID不能为空")
    private Long enterpriseId;

    /**
     * 操作模块
     */
    @Schema(description = "操作模块", example = "合同类型", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "操作模块不能为空")
    @Size(max = 50, message = "操作模块长度不能超过50")
    private String module;

    /**
     * 操作内容
     */
    @Schema(description = "操作内容", example = "新增合同类型：危险品运输合同")
    @Size(max = 500, message = "操作内容长度不能超过500")
    private String content;

    /**
     * 请求路径
     */
    @Schema(description = "请求路径", example = "/api/contract/type/save", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "请求路径不能为空")
    @Size(max = 100, message = "请求路径长度不能超过100")
    private String url;

    /**
     * 请求方法
     */
    @Schema(description = "请求方法", example = "POST")
    @Size(max = 200, message = "请求方法长度不能超过200")
    private String method;

    /**
     * 请求参数
     */
    @Schema(description = "请求参数", example = "{\"name\":\"危险品运输合同\",\"seq\":8}")
    private String param;

    /**
     * 请求结果 0失败 1成功
     */
    @Schema(description = "请求结果 0失败 1成功", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "请求结果标识不能为空")
    @Range(min = 0, max = 1, message = "请求结果标识只能为0或1")
    private Integer successFlag;

    /**
     * 失败原因（请求失败时填写）
     */
    @Schema(description = "失败原因（请求失败时填写）", example = "分类名称已存在：办公耗材，请更换名称后重试")
    private String failReason;

    /**
     * 请求IP地址
     */
    @Schema(description = "请求IP地址", example = "192.168.1.103")
    @Size(max = 100, message = "IP地址长度不能超过100")
    private String ip;

    /**
     * 浏览器标识（User-Agent）
     */
    @Schema(description = "浏览器标识（User-Agent）", example = "Mozilla/5.0 (Windows NT 10.0; Win64; x64)")
    @Size(max = 1000, message = "User-Agent长度不能超过1000")
    private String userAgent;
}
