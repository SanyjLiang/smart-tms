package com.zeroone.star.syslog.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.syslog.DataTracerDTO;
import com.zeroone.star.project.dto.j2.syslog.DataTracerQueryDTO;
import com.zeroone.star.project.vo.j2.syslog.DataTracerDetailVO;
import com.zeroone.star.project.vo.j2.syslog.DataTracerVO;
import com.zeroone.star.syslog.entity.DataTracer;

/**
 * <p>
 * 描述：单据操作日志服务接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author PlanA
 * @version 1.0.0
 */
public interface IDataTracerService extends IService<DataTracer> {

    /**
     * 条件 + 分页查询单据日志
     * @param queryDTO 查询条件
     * @return 分页数据，无数据时返回空列表且 total = 0
     */
    PageDTO<DataTracerVO> listDataTracer(DataTracerQueryDTO queryDTO);

    /**
     * 查询单据日志详情
     * @param dataTracerId 日志主键
     * @return 详情数据，记录不存在时返回 null
     */
    DataTracerDetailVO getDataTracerDetail(Long dataTracerId);

    /**
     * 写入单据操作日志，异常只记录日志不外抛，避免影响主业务
     * @param dataTracerDTO 日志数据
     */
    void saveOperateRecord(DataTracerDTO dataTracerDTO);
}
