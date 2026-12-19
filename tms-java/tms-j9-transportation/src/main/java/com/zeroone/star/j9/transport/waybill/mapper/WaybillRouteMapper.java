package com.zeroone.star.j9.transport.waybill.mapper;

import com.zeroone.star.j9.transport.waybill.entity.WaybillPathDO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import com.zeroone.star.j9.transport.waybill.entity.WaybillPathDO;
import java.util.List;

import java.util.List;

/**
 * 运单路线地点的数据访问接口。
 */
@Mapper
public interface WaybillRouteMapper {
    /** 调用方必须先按企业锁定所属运单，再访问其路线。 */
    int deleteByWaybillId(@Param("waybillId") String waybillId);

    int insertBatch(@Param("paths") List<WaybillPathDO> paths);

    List<WaybillPathDO> selectByWaybillId(@Param("waybillId") String waybillId);

    /**
     * 读取一张运单的路径，按地点类型和路径主键排序。
     *
     * @param waybillId 字符串形式的运单主键，对应路径表的字符型运单 ID 列
     * @return 路径地点列表。查无记录时返回空列表
     */
    List<WaybillPathDO> selectPathsByWaybillId(@Param("waybillId") String waybillId);

    /**
     * 批量读取当前页运单的路径地点，按运单主键、地点类型和路径主键排序。
     *
     * @param waybillIds 字符串形式的运单主键，对应路径表的字符型运单 ID 列
     * @return 匹配的路径地点。ID 集合为空或查无记录时返回空列表
     */
    List<WaybillPathDO> selectPathsByWaybillIds(@Param("waybillIds") List<String> waybillIds);

}
