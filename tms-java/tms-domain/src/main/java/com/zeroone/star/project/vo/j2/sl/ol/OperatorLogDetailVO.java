package com.zeroone.star.project.vo.j2.sl.ol;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;
import lombok.ToString;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：操作日志详情显示对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author ZhangZikun6666
 * @version 1.0.0
 */
@Schema(description = "操作日志详情显示对象")
@Data
@EqualsAndHashCode(callSuper = true)
@ToString(callSuper = true)
public class OperatorLogDetailVO extends OperatorLogVO {
    /**
     * 企业ID
     */
    @Schema(description = "企业ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long enterpriseId;

    /**
     * 操作内容
     */
    @Schema(description = "操作内容", example = "新增合同类型：危险品运输合同")
    private String content;

    /**
     * 请求方法
     */
    @Schema(description = "请求方法", example = "POST")
    private String method;

    /**
     * 请求参数
     */
    @Schema(description = "请求参数", example = "{\"name\":\"危险品运输合同\",\"seq\":8}")
    private String param;

    /**
     * 失败原因
     */
    @Schema(description = "失败原因", example = "分类名称已存在：办公耗材，请更换名称后重试")
    private String failReason;

    /**
     * 请求IP地址
     */
    @Schema(description = "请求IP地址", example = "192.168.1.103")
    private String ip;

    /**
     * 浏览器标识（User-Agent）
     */
    @Schema(description = "浏览器标识（User-Agent）", example = "Mozilla/5.0 (Windows NT 10.0; Win64; x64)")
    private String userAgent;

    /**
     * 更新时间
     */
    @Schema(description = "更新时间", example = "2026-10-14 08:58:02")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime updateTime;
}
