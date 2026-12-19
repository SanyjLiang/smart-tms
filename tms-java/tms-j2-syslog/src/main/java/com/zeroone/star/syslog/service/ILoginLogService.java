package com.zeroone.star.syslog.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sl.ll.LoginLogAddDTO;
import com.zeroone.star.project.query.j2.sl.ll.LoginLogQuery;
import com.zeroone.star.project.vo.j2.sl.ll.LoginLogKeyDataVo;
import com.zeroone.star.project.vo.j2.sl.ll.LoginLogVo;
import com.zeroone.star.syslog.entity.LoginLog;
import com.baomidou.mybatisplus.extension.service.IService;

/**
 * <p>
 * 用户登录日志 服务类
 * </p>
 *
 * @author shouwang
 * @since 2026-11-23
 */
public interface ILoginLogService extends IService<LoginLog> {
    /**
     * 描述： 分页查询登录日志列表
     *
     * @param query,
     * @return com.zeroone.star.project.dto.PageDTO<com.zeroone.star.project.vo.j2.sl.ll.LoginLogKeyDataVo>
     */
    PageDTO<LoginLogKeyDataVo> LoginLogListAll(LoginLogQuery query,Long enterpriseId);

    /**
     * 描述：根据ID查询登录日志详情
     *
     * @param id,
     * @return com.zeroone.star.project.vo.j2.sl.ll.LoginLogVo
     */
    LoginLogVo getLoginLogDetail(Long id,Long enterpriseId);


    /**
     * 描述：新增登录日志
     *
     * @param addDTO,
     * @return boolean
     */
    boolean addLoginLog(LoginLogAddDTO addDTO);
}
