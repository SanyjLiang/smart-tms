package com.zeroone.star.syslog.service.impl;

import com.zeroone.star.project.dto.j2.sl.ol.OperatorLogAddDTO;
import com.zeroone.star.project.vo.j2.sl.ol.OperatorLogDetailVO;
import com.zeroone.star.project.vo.j2.sl.ol.OperatorLogVO;
import com.zeroone.star.syslog.entity.OperatorLog;
import org.mapstruct.Mapper;
import org.mapstruct.ReportingPolicy;

/**
 * <p>
 * 描述：操作日志对象转换器（MapStruct）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author ZhangZikun6666
 * @version 1.0.0
 */
@Mapper(componentModel = "spring", unmappedTargetPolicy = ReportingPolicy.IGNORE)
public interface MsOperatorLogMapper {
    /**
     * 操作日志实体转换为列表显示对象
     * @param entity 操作日志实体
     * @return 列表显示对象
     */
    OperatorLogVO entityToVO(OperatorLog entity);

    /**
     * 操作日志实体转换为详情显示对象
     * @param entity 操作日志实体
     * @return 详情显示对象
     */
    OperatorLogDetailVO entityToDetailVO(OperatorLog entity);

    /**
     * 新增操作日志 DTO 转换为实体
     * @param dto 新增操作日志数据对象
     * @return 操作日志实体
     */
    OperatorLog addDtoToEntity(OperatorLogAddDTO dto);
}
