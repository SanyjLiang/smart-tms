package com.zeroone.star.project.query.j2.sl.ll;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import lombok.Data;
import lombok.EqualsAndHashCode;
import lombok.ToString;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.Date;

/**
 * <p>
 * 描述：登录日志查询
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author shouwang
 * @version 1.0.0
 */

@Data
@EqualsAndHashCode(callSuper = true)
@ToString(callSuper = true)
@Schema(description = "登录日志查询")
public class LoginLogQuery extends PageQuery {

    /**
     * 关键字: 用户名/登录IP/备注
     */
    @Schema(description = "关键字: 用户名/登录IP/备注", example = "张三")
    private String keyWords;
    /**
     * 登录时间范围-开始（含当天），前端日期选择器 yyyy-MM-dd
     */
    @Schema(description = "登录时间范围-开始（含当天）", example = "2026-10-01")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private LocalDate beginTime;

    /**
     * 登录时间范围-结束（含当天），前端日期选择器 yyyy-MM-dd
     */
    @Schema(description = "登录时间范围-结束（含当天）", example = "2026-10-14")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private LocalDate endTime;
    /**
     * 登录结果: 0-成功，1-失败 2-退出
     */
    @Schema(description = "登录结果: 0-成功，1-失败 2-退出",example = "1")
    @Min(value = 0, message = "登录结果非法")
    @Max(value = 2, message = "登录结果非法")
    private Integer loginResult;
}
