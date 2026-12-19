package com.zeroone.star.project.j2.syslog;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.syslog.DataTracerDTO;
import com.zeroone.star.project.dto.j2.syslog.DataTracerQueryDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.syslog.DataTracerDetailVO;
import com.zeroone.star.project.vo.j2.syslog.DataTracerVO;

/**
 * <p>
 * 描述：单据日志接口（系统日志 - 单据操作追踪）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author PlanA
 * @version 1.0.0
 */
public interface DataTracerApis {
    /**
     * 获取单据日志列表（条件 + 分页）
     * 对应接口：GET /data/tracer/log/query，筛选条件与分页参数通过 Query 传递
     * 提示：按单据类型、单据ID、操作类型、操作人、操作时间范围可选过滤，默认按 data_tracer_id 倒序
     * 权限点：system:dataTracer:query
     * @param queryDTO 查询条件
     * @return 单据日志分页数据，无数据时返回空列表且 total = 0
     */
    JsonVO<PageDTO<DataTracerVO>> queryDataTracerLog(DataTracerQueryDTO queryDTO);

    /**
     * 获取单据日志详情
     * 对应接口：GET /data/tracer/extData/{dataTracerId}
     * 提示：记录不存在时返回 DATA_NOT_EXIST；extra_data 为空时只返回基础字段
     * 权限点：system:dataTracer:detail
     * @param dataTracerId 单据日志主键
     * @return 单据日志详情，含变更前/后对象与差异内容
     */
    JsonVO<DataTracerDetailVO> getDataTracerExtData(Long dataTracerId);

    /**
     * 新增单据操作日志
     * 对应接口：POST /data/tracer/log/add
     * 提示：业务服务在保存/更新/删除/审核成功时调用，建议异步写入，异常只记录日志不外抛，
     *      操作人信息由服务端从凭证注入，优先级高于入参
     * 权限点：system:dataTracer:add；若仅做进程内调用，可将本方法下沉到 Service 层
     * @param dataTracerDTO 日志数据
     * @return 新增结果
     */
    default JsonVO<String> saveOperateRecord(DataTracerDTO dataTracerDTO) {
        return null;
    }
}
