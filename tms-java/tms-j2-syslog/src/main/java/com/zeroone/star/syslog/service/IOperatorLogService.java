package com.zeroone.star.syslog.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sl.ol.OperatorLogAddDTO;
import com.zeroone.star.project.query.j2.sl.ol.OperatorLogQuery;
import com.zeroone.star.project.vo.j2.sl.ol.OperatorLogDetailVO;
import com.zeroone.star.project.vo.j2.sl.ol.OperatorLogVO;
import com.zeroone.star.syslog.entity.OperatorLog;

/**
 * <p>
 * 描述：操作日志服务接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author ZhangZikun6666
 * @version 1.0.0
 */
public interface IOperatorLogService extends IService<OperatorLog> {
    /**
     * 分页条件查询操作日志关键列表
     * @param query 分页与筛选条件
     * @return 操作日志分页结果
     */
    PageDTO<OperatorLogVO> listOperatorLogs(OperatorLogQuery query);

    /**
     * 根据主键查询操作日志完整详情
     * @param operateLogId 操作日志主键ID
     * @return 操作日志详情；不存在或参数非法时返回 null
     */
    OperatorLogDetailVO getOperatorLogDetail(Long operateLogId);

    /**
     * 新增操作日志记录
     * @param addDTO 新增操作日志数据对象
     * @return 新增操作日志主键ID；保存失败时返回 null
     */
    Long saveOperatorLog(OperatorLogAddDTO addDTO);
}
