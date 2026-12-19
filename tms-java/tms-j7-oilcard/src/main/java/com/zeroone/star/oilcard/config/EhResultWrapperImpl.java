package com.zeroone.star.oilcard.config;

import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.EhResultWrapper;
import com.zeroone.star.project.vo.JsonVO;
import org.springframework.stereotype.Component;

/**
 * <p>描述：全局异常响应数据包装器实现</p>
 * <p>版权：&copy;01星球</p>
 * @author jiuwei
 * @version 1.0.0
 */
@Component
public class EhResultWrapperImpl implements EhResultWrapper {

    @Override
    public Object getResult(String message, ResultStatus status) {
        return JsonVO.create(null, status.getCode(), message);
    }
}
