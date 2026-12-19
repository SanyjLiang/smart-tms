package com.zeroone.star.syslog.service.impl;

import com.zeroone.star.project.dto.j2.sl.ll.LoginLogAddDTO;
import com.zeroone.star.project.vo.j2.sl.ll.LoginLogKeyDataVo;
import com.zeroone.star.project.vo.j2.sl.ll.LoginLogVo;
import com.zeroone.star.syslog.entity.LoginLog;
import org.mapstruct.Mapper;
import org.mapstruct.ReportingPolicy;

/**
 * <p>
 * 描述：
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author shouwang
 * @version 1.0.0
 */
@Mapper(componentModel = "spring",unmappedTargetPolicy = ReportingPolicy.WARN)
public interface MsLoginLogMapper {

    /**
     * 描述：LoginLogAddDTO对象转化为LoginLog对象
     *
     * @param loginLogAddDTO 登录日志DTO
     * @return 登录日志
     */
    LoginLog loginLogAddDTOToLoginLog(LoginLogAddDTO loginLogAddDTO);

    /**
     * 描述：LoginLog对象转化为LoginLogVo对象
     *
     * @param loginLog 登录日志
     * @return 登录日志VO
     */
    LoginLogVo loginLogToLoginLogVo(LoginLog loginLog);
    
    /**
     * 描述：LoginLog对象转化为LoginLogKeyDataVo对象
     *
     * @param loginLog 登录日志
     * @return 登录日志KeyDataVo
     */
    LoginLogKeyDataVo loginLogToLoginLogKeyDataVo(LoginLog loginLog);


}
