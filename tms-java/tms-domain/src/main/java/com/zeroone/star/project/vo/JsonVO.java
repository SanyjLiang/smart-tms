package com.zeroone.star.project.vo;

import com.fasterxml.jackson.annotation.JsonInclude;
import com.zeroone.star.project.enums.ResultStatus;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

import java.io.Serializable;

/**
 * <p>
 * 描述：前后端数据对接数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 阿伟学长
 * @version 1.0.0
 */
@Data
@AllArgsConstructor
@NoArgsConstructor
public class JsonVO<T> implements Serializable {
    /**
     * 状态码
     */
    @Schema(description = "状态码。10000-成功；9995-参数校验失败(data 为 [字段名]提示)；9999-业务失败；"
            + "9994-服务器错误；9996-ContentType错误；9997-功能未实现；9998-服务器繁忙；"
            + "401-未登录或 TOKEN 已过期；403-无权限。"
            + "注意：业务错误时 HTTP 状态码仍为 200，请以 body.code 判断",
            example = "10000", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer code;

    /**
     * 提示消息
     */
    @Schema(description = "提示消息", example = "操作成功", requiredMode = Schema.RequiredMode.REQUIRED)
    private String message;

    /**
     * 数据对象
     */
    @JsonInclude(JsonInclude.Include.ALWAYS)
    @Schema(description = "数据对象。成功时为业务数据；业务失败时通常为 null；"
            + "参数校验失败(9995)时为具体字段提示，如 [amount]金额不能为空",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private T data;

    /**
     * 通过结果枚举设置状态码和提示消息
     * @param resultStatus 结果状态枚举
     */
    private void setStatus(ResultStatus resultStatus) {
        this.setMessage(resultStatus.getMessage());
        this.setCode(resultStatus.getCode());
    }

    /**
     * 静态构建方式
     * @param data         获取的数据
     * @param resultStatus 提示信息
     * @param <T>          JsonVO嵌套元素类型
     * @return 返回创建的JSON VO对象
     */
    public static <T> JsonVO<T> create(T data, ResultStatus resultStatus) {
        JsonVO<T> result = new JsonVO<>();
        result.setStatus(resultStatus);
        result.setData(data);
        return result;
    }

    /**
     * 静态构建方式
     * @param data    获取的数据
     * @param code    状态码
     * @param message 提示信息
     * @param <T>     JsonVO嵌套元素类型
     * @return 返回创建的JSON VO对象
     */
    public static <T> JsonVO<T> create(T data, int code, String message) {
        JsonVO<T> result = new JsonVO<>();
        result.setCode(code);
        result.setMessage(message);
        result.setData(data);
        return result;
    }

    /**
     * 静态构建处理成功数据对象
     * @param data 数据对象
     * @param <T>  JsonVO嵌套元素类型
     * @return 返回创建的JSON VO对象
     */
    public static <T> JsonVO<T> success(T data) {
        return create(data, ResultStatus.SUCCESS);
    }

    /**
     * 静态构建处理失败数据对象
     * @param data 数据对象
     * @param <T>  JsonVO嵌套元素类型
     * @return 返回创建的JSON VO对象
     */
    public static <T> JsonVO<T> fail(T data) {
        return create(data, ResultStatus.FAIL);
    }

    /**
     * 静态构建处理失败数据对象
     * @param message 提示信息
     * @param <T>     JsonVO嵌套元素类型
     * @return 返回创建的JSON VO对象
     */
    public static <T> JsonVO<T> fail(String message) {
        return create(null, ResultStatus.FAIL.getCode(), message);
    }
}
