package com.zeroone.star.bizoffice.mapper.flow;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.bizoffice.entity.flow.FlowInstanceDO;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.util.List;
import java.util.Map;

/**
 * <p>
 * 描述：流程实例 Mapper 接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author tsubaking
 * @version 1.0.0
 */
public interface FlowMapper extends BaseMapper<FlowInstanceDO> {

    /**
     * 批量查询员工姓名，用于把发起人ID（initiator_id）转成员工真实姓名（actual_name）
     * 没办法只能这样，因为表里面只有ID，没有姓名，得跨表去查，要不就是后期用OpenFeign
     * @param ids 员工ID集合，可为空（为空时不调用即可）
     * @return 每行包含 employee_id 与 actual_name 两列
     */
    @Select("<script>" +
            "SELECT employee_id, actual_name FROM t_employee " +
            "WHERE employee_id IN " +
            "<foreach collection='ids' item='id' open='(' separator=',' close=')'>#{id}</foreach>" +
            "</script>")
    List<Map<String, Object>> selectEmployeeNames(@Param("ids") List<Long> ids);
}
