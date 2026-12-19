package com.zeroone.star.sysmanager.exception;

import com.zeroone.star.project.enums.ResultStatus;
import lombok.Getter;

/**
 * <p>
 * 描述：字典类型参数及业务异常
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 世界
 * @version 1.0.0
 */
@Getter
public class DictTypeException extends RuntimeException {

    private static final long serialVersionUID = 1L;

    /** 统一响应使用的状态定义。 */
    private final ResultStatus resultStatus;

    /** 保存业务状态和返回给前端的提示信息。 */
    public DictTypeException(ResultStatus resultStatus, String message) {
        super(message);
        this.resultStatus = resultStatus;
    }
}
