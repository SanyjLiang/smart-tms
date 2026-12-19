package com.zeroone.star.syslog.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sl.cl.ChangeLogAddDTO;
import com.zeroone.star.project.dto.j2.sl.cl.ChangeLogModifyDTO;
import com.zeroone.star.project.query.j2.sl.cl.ChangeLogQuery;
import com.zeroone.star.project.vo.j2.sl.cl.ChangeLogVO;
import com.zeroone.star.syslog.entity.ChangeLog;

/**
 * <p>
 * 更新日志服务接口
 * </p>
 *
 * @author 你的名字
 * @since 2026-11-21
 */
public interface IChangeLogService extends IService<ChangeLog> {

    /** 分页查询更新日志 */
    PageDTO<ChangeLogVO> listAll(ChangeLogQuery query);

    /** 查询更新日志详情 */
    ChangeLogVO getDetail(Long changeLogId);

    /** 新增更新日志 */
    boolean addChangeLog(ChangeLogAddDTO dto);

    /** 修改更新日志 */
    boolean modifyChangeLog(ChangeLogModifyDTO dto);
}
