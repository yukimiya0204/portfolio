$projectDir = 'C:\work\directX\directx12\elekibear\elekibear'
$projPath = Join-Path $projectDir 'elekibear.vcxproj'
$filtersPath = Join-Path $projectDir 'elekibear.vcxproj.filters'

[xml]$proj = Get-Content $projPath
$nsUri = $proj.Project.NamespaceURI
$nsMgr = New-Object System.Xml.XmlNamespaceManager($proj.NameTable)
$nsMgr.AddNamespace('msb',$nsUri)

$allFiles = Get-ChildItem -Path $projectDir -Recurse -File | Where-Object {
    $_.FullName -notmatch '\\x64\\' -and
    $_.Name -notin @('elekibear.vcxproj','elekibear.vcxproj.filters','elekibear.vcxproj.user')
}

function To-RelPath($file, $root) {
    return ($file.FullName.Substring($root.Length + 1)).Replace('/','\\')
}

$cppFiles = $allFiles | Where-Object { $_.Extension -eq '.cpp' } | ForEach-Object { To-RelPath $_ $projectDir } | Sort-Object -Unique
$hFiles = $allFiles | Where-Object { $_.Extension -in @('.h','.hpp') } | ForEach-Object { To-RelPath $_ $projectDir } | Sort-Object -Unique
$hlslFiles = $allFiles | Where-Object { $_.Extension -eq '.hlsl' } | ForEach-Object { To-RelPath $_ $projectDir } | Sort-Object -Unique
$noneFiles = $allFiles | Where-Object { $_.Extension -notin @('.cpp','.h','.hpp','.hlsl') } | ForEach-Object { To-RelPath $_ $projectDir } | Sort-Object -Unique

foreach($xpath in @('//msb:ClCompile','//msb:ClInclude','//msb:FxCompile','//msb:None','//msb:Image')) {
    $nodes = @($proj.SelectNodes($xpath,$nsMgr))
    foreach($n in $nodes){ [void]$n.ParentNode.RemoveChild($n) }
}

function New-ItemGroup([xml]$xml, [string]$ns) {
    return $xml.CreateElement('ItemGroup',$ns)
}

$igCompile = New-ItemGroup $proj $nsUri
foreach($f in $cppFiles){
    $node = $proj.CreateElement('ClCompile',$nsUri)
    [void]$node.SetAttribute('Include',$f)
    [void]$igCompile.AppendChild($node)
}
[void]$proj.Project.AppendChild($igCompile)

$igInclude = New-ItemGroup $proj $nsUri
foreach($f in $hFiles){
    $node = $proj.CreateElement('ClInclude',$nsUri)
    [void]$node.SetAttribute('Include',$f)
    [void]$igInclude.AppendChild($node)
}
[void]$proj.Project.AppendChild($igInclude)

$igFx = New-ItemGroup $proj $nsUri
foreach($f in $hlslFiles){
    $node = $proj.CreateElement('FxCompile',$nsUri)
    [void]$node.SetAttribute('Include',$f)

    $isPixel = ($f -like '*BasicPixelShader.hlsl')
    $entry = if($isPixel){'BasicPS'} else {'BasicVS'}
    $type = if($isPixel){'Pixel'} else {'Vertex'}

    foreach($cfg in @('Debug|x64','Debug|Win32','Release|Win32','Release|x64')){
        $st = $proj.CreateElement('ShaderType',$nsUri)
        [void]$st.SetAttribute('Condition',"'`$(Configuration)|`$(Platform)'=='$cfg'")
        $st.InnerText = $type
        [void]$node.AppendChild($st)
    }

    foreach($cfg in @('Debug|Win32','Release|Win32','Debug|x64','Release|x64')){
        $ep = $proj.CreateElement('EntryPointName',$nsUri)
        [void]$ep.SetAttribute('Condition',"'`$(Configuration)|`$(Platform)'=='$cfg'")
        $ep.InnerText = $entry
        [void]$node.AppendChild($ep)

        if(-not $isPixel){
            $sm = $proj.CreateElement('ShaderModel',$nsUri)
            [void]$sm.SetAttribute('Condition',"'`$(Configuration)|`$(Platform)'=='$cfg'")
            $sm.InnerText = '5.0'
            [void]$node.AppendChild($sm)
        }
    }

    [void]$igFx.AppendChild($node)
}
[void]$proj.Project.AppendChild($igFx)

$igNone = New-ItemGroup $proj $nsUri
foreach($f in $noneFiles){
    $node = $proj.CreateElement('None',$nsUri)
    [void]$node.SetAttribute('Include',$f)
    [void]$igNone.AppendChild($node)
}
[void]$proj.Project.AppendChild($igNone)

$includeValue = '$(ProjectDir);$(ProjectDir)app;$(ProjectDir)actor\object;$(ProjectDir)actor\model;$(ProjectDir)common;$(ProjectDir)common\buffer;$(ProjectDir)common\heap;$(ProjectDir)common\tex;$(ProjectDir)scene;$(ProjectDir)scene\scenes;$(ProjectDir)%(AdditionalIncludeDirectories)'
$clNodes = @($proj.SelectNodes('//msb:ItemDefinitionGroup/msb:ClCompile',$nsMgr))
foreach($cl in $clNodes){
    $aid = $cl.SelectSingleNode('msb:AdditionalIncludeDirectories',$nsMgr)
    if($null -eq $aid){
        $aid = $proj.CreateElement('AdditionalIncludeDirectories',$nsUri)
        [void]$cl.AppendChild($aid)
    }
    $aid.InnerText = $includeValue
}

$proj.Save($projPath)

[xml]$filters = Get-Content $filtersPath
$fNsUri = $filters.Project.NamespaceURI
$fNsMgr = New-Object System.Xml.XmlNamespaceManager($filters.NameTable)
$fNsMgr.AddNamespace('msb',$fNsUri)

foreach($xpath in @('//msb:Filter','//msb:ClCompile','//msb:ClInclude','//msb:FxCompile','//msb:None','//msb:Image')) {
    $nodes = @($filters.SelectNodes($xpath,$fNsMgr))
    foreach($n in $nodes){ [void]$n.ParentNode.RemoveChild($n) }
}

$allIncluded = @($cppFiles + $hFiles + $hlslFiles + $noneFiles)
$filterSet = New-Object 'System.Collections.Generic.HashSet[string]'
foreach($rel in $allIncluded){
    $dir = [System.IO.Path]::GetDirectoryName($rel)
    if([string]::IsNullOrWhiteSpace($dir)){ continue }
    $parts = $dir -split '\\'
    $acc = ''
    foreach($p in $parts){
        $acc = if($acc){ "$acc\\$p" } else { $p }
        [void]$filterSet.Add($acc)
    }
}

$igFilter = $filters.CreateElement('ItemGroup',$fNsUri)
foreach($flt in ($filterSet | Sort-Object)){
    $fnode = $filters.CreateElement('Filter',$fNsUri)
    [void]$fnode.SetAttribute('Include',$flt)
    $uid = $filters.CreateElement('UniqueIdentifier',$fNsUri)
    $uid.InnerText = '{' + [guid]::NewGuid().ToString() + '}'
    [void]$fnode.AppendChild($uid)
    [void]$igFilter.AppendChild($fnode)
}
[void]$filters.Project.AppendChild($igFilter)

function Add-FilterItems([xml]$xml,[string]$ns,[string]$itemName,[string[]]$paths){
    $ig = $xml.CreateElement('ItemGroup',$ns)
    foreach($p in $paths){
        $n = $xml.CreateElement($itemName,$ns)
        [void]$n.SetAttribute('Include',$p)
        $dir = [System.IO.Path]::GetDirectoryName($p)
        if(-not [string]::IsNullOrWhiteSpace($dir)){
            $f = $xml.CreateElement('Filter',$ns)
            $f.InnerText = $dir.Replace('/','\\')
            [void]$n.AppendChild($f)
        }
        [void]$ig.AppendChild($n)
    }
    [void]$xml.Project.AppendChild($ig)
}

Add-FilterItems $filters $fNsUri 'ClCompile' $cppFiles
Add-FilterItems $filters $fNsUri 'ClInclude' $hFiles
Add-FilterItems $filters $fNsUri 'FxCompile' $hlslFiles
Add-FilterItems $filters $fNsUri 'None' $noneFiles

$filters.Save($filtersPath)

Write-Output 'Project and filters synced to explorer structure.'
