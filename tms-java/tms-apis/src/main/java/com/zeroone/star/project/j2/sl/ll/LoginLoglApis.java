package com.zeroone.star.project.j2.sl.ll;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sl.ll.LoginLogAddDTO;
import com.zeroone.star.project.query.j2.sl.ll.LoginLogQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sl.ll.LoginLogKeyDataVo;
import com.zeroone.star.project.vo.j2.sl.ll.LoginLogVo;
import jakarta.validation.constraints.NotNull;

/**
 * <p>
 * 描述：登录日志接口定义
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author shouwang
 * @version 1.0.0
 */

public interface LoginLoglApis {

    /**
     * 描述：获取登录日志列表
     *
     * @param query,
     * @return com.zeroone.star.project.vo.JsonVO<com.zeroone.star.project.dto.PageDTO<com.zeroone.star.project.vo.j2.sl.ll.LlKeyDataVo>>
     */

    JsonVO<PageDTO<LoginLogKeyDataVo>> queryLlDataList(LoginLogQuery query);

    /**
     * 描述：获取登录日志详情
     *
     * @param LongLogId
     * @return com.zeroone.star.project.vo.JsonVO<com.zeroone.star.project.vo.j2.sl.ll.LlVo>
     */

    JsonVO<LoginLogVo> getLlDetail(@NotNull(message = "登录日志ID不能为空") Long LongLogId);

    /**
     * 描述：添加登录日志 (提供给其他模块 写入登录日志记录的对接接口)
     *
     * @param addDTO
     * @return com.zeroone.star.project.vo.JsonVO<java.lang.Boolean>
     */

    JsonVO<String> addLoginLog(LoginLogAddDTO addDTO);

}
