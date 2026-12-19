package com.zeroone.star.project.j2.sl.ol;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sl.ol.OperatorLogAddDTO;
import com.zeroone.star.project.query.j2.sl.ol.OperatorLogQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sl.ol.OperatorLogDetailVO;
import com.zeroone.star.project.vo.j2.sl.ol.OperatorLogVO;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.RequestParam;

/**
 * <p>
 * 描述：操作日志接口定义（系统日志 - 操作日志）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author ZhangZikun6666
 * @version 1.0.0
 */
public interface OperatorLogApis {
    /**
     * 获取操作日志列表（条件 + 分页）
     * 对应流程：操作日志分页条件查询流程（列表仅返回关键数据，支持按关键字、操作人、操作时间范围筛选）
     * 建议路径：GET /syslog/operate-log/query-list
     * @param query 分页与筛选查询条件
     * @return 操作日志分页关键数据
     */
    JsonVO<PageDTO<OperatorLogVO>> queryOperatorLogList(@Valid OperatorLogQuery query);

    /**
     * 获取操作日志详情
     * 对应流程：获取操作日志详情流程（携带日志主键ID请求完整日志信息，包含入参、环境、异常信息等）
     * 建议路径：GET /syslog/operate-log/query-detail
     * @param operateLogId 操作日志主键ID
     * @return 完整操作日志详情
     */
    JsonVO<OperatorLogDetailVO> queryOperatorLogDetail(
            @RequestParam("operateLogId") Long operateLogId);

    /**
     * 新增操作日志（提供给其他业务模块调用）
     * 对应流程：新增操作日志接口流程（校验必填项并补全时间后入库，调用异常时不阻塞主业务）
     * 建议路径：POST /syslog/operate-log/add
     * @param addDTO 新增操作日志数据对象
     * @return 新增操作日志主键ID
     */
    JsonVO<Long> addOperatorLog(@Valid OperatorLogAddDTO addDTO);
}
