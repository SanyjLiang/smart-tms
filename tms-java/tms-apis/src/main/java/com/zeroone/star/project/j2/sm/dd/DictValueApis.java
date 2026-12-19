package com.zeroone.star.project.j2.sm.dd;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.dd.DictValueAddDTO;
import com.zeroone.star.project.dto.j2.sm.dd.DictValueDTO;
import com.zeroone.star.project.query.j2.sm.dd.DictValueNameQuery;
import com.zeroone.star.project.query.j2.sm.dd.DictValueQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sm.dd.DictValueNameVO;
import com.zeroone.star.project.vo.j2.sm.dd.DictValueVO;
import io.swagger.v3.core.util.Json;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.RequestBody;

import java.util.List;

public interface DictValueApis {

    public JsonVO<List<DictValueNameVO>> queryDictValueNameList(DictValueNameQuery dictValueNameQuery);

    public JsonVO<PageDTO<DictValueVO>> queryDictValueList(DictValueQuery dictValueQuery);

    public JsonVO<Long> addDictValue(@RequestBody DictValueAddDTO dictValueAddDTO);

    public JsonVO<Long> modifyDictValue(@RequestBody DictValueDTO dictValueDTO);

    public JsonVO<Long> deleteDictValue(@PathVariable Long dictKeyId, @PathVariable Long dictValueId);
}
