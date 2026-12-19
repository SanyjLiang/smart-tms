package com.zeroone.star.syslog.service.impl;

import com.zeroone.star.project.dto.j2.sl.cl.ChangeLogAddDTO;
import com.zeroone.star.project.dto.j2.sl.cl.ChangeLogModifyDTO;
import com.zeroone.star.project.vo.j2.sl.cl.ChangeLogVO;
import com.zeroone.star.syslog.entity.ChangeLog;
import org.mapstruct.Mapper;
import org.mapstruct.ReportingPolicy;

/**
 * <p>
 * 更新日志对象转换器（MapStruct）
 * </p>
 *
 * @author 你的名字
 * @since 2026-11-21
 */
@Mapper(componentModel = "spring", unmappedTargetPolicy = ReportingPolicy.IGNORE)
public interface MsChangeLogMapper {

    /** ChangeLog -> ChangeLogVO */
    ChangeLogVO changeLogToVO(ChangeLog entity);

    /** ChangeLogAddDTO -> ChangeLog */
    ChangeLog addDtoToEntity(ChangeLogAddDTO dto);

    /** ChangeLogModifyDTO -> ChangeLog */
    ChangeLog modifyDtoToEntity(ChangeLogModifyDTO dto);
}
